#include "cars.hpp"
#include "Car.hpp"
#include "Function.hpp"
#include "Game.hpp"
#include "Player.hpp"
#include "GameSession.hpp"
#include "Gang.hpp"
#include "Globals.hpp"
#include "ScriptManager.hpp"
#include "ScriptThread.hpp"
#include "TextTable.hpp"
#include "enums.hpp"
#include "gtx_0x106C.hpp"
#include "jobs.hpp"
#include "map_0x370.hpp"
#include "minimap.hpp"
#include "winmain.hpp"
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <utility>
#include <vector>

namespace PortCars
{
namespace
{
const s32 kModels = 256;
const s32 kBlocks = 256;
const s32 kNameSize = 40;

struct Parked
{
    s32 mModel;
    s32 mRemap; // -1: as made
    f32 mX, mY;
};

// A zone's information as the traffic reads it (gmp_zone_info): the car density and the shares in 1000 of good, bad,
// police and gang cars.
struct Ratios
{
    u16 mDensity, mGood, mBad, mPolice, mGang;
};
const Ratios kDefaultRatios = {500, 300, 300, 100, 0}; // Map_0x370::do_process_loaded_zone_data

// Another district's script: a MAP_ZONE_SET (its zone's name, its values, 0xFFFF for one kept) and a SET_GANG_INFO (the
// gang's name, its car, and whether the respect meters show it: an arrow colour and respect for kills).
struct ZoneSet
{
    char mName[32];
    Ratios mRatios;
};
struct GangInfo
{
    char mName[32];
    s32 mModel;
    bool mMeter;
};

// Each district's file names (the .seq file's MAIN blocks) and what its files give, read once: the ways each car is
// found; for the districts not played its cars' classes and weights in the traffic, its classes' lengths, its parked
// cars, gangs and zones' information.
struct DistrictFiles
{
    char mSty[64];
    char mScr[64];
    char mGmp[64];
    bool mRead;
    u8 mWays[kModels];
    s8 mClass[kModels];
    u8 mWeight[kModels];
    s32 mClassSize[3];
    std::vector<Parked> mParked;
    std::vector<ZoneSet> mSets;
    std::vector<GangInfo> mGangs;
};
DistrictFiles sDistricts[kMaxDistricts];
s32 sNumDistricts = -1;
s32 sDistrict = -1;

Car sCars[kModels];
wchar_t sNames[kModels][kNameSize];
s32 sNumCars;

// The district played: per block its zone's information (an index of the map's, -1 none) and the gang whose territory it
// is (-1 none), the gangs' cars, the parked cars.
s16 sInfoAt[kBlocks][kBlocks];
s8 sGangAt[kBlocks][kBlocks];
std::vector<Gang*> sGangs;
std::vector<Parked> sParked;

// One district not played, read for a car's page (ReadyOther): per block its information (an index of sOtherRatios,
// -1 none) and gang (an index of sOtherGangCars, -1 none).
s32 sOther = -1;
s16 sOtherInfo[kBlocks][kBlocks];
s8 sOtherGang[kBlocks][kBlocks];
std::vector<Ratios> sOtherRatios;
std::vector<s32> sOtherGangCars;

// Not cars to find: the hot dog van's dummies, the train's parts, the wrecks.
bool Listed(s32 model)
{
    using namespace car_model_enum;
    return model != HOTDOG_D1 && model != HOTDOG_D2 && model != HOTDOG_D3 && model != HOTDOG_D4 && model != TRAIN &&
        model != TRAINCAB && model != TRAINFB && !(model >= WRECK0 && model <= WRECK9);
}

bool SameName(const char* pA, const char* pB)
{
    for (; *pA && *pB; pA++, pB++)
    {
        const char a = *pA == '/' ? '\\' : (*pA >= 'A' && *pA <= 'Z' ? *pA + 32 : *pA);
        const char b = *pB == '/' ? '\\' : (*pB >= 'A' && *pB <= 'Z' ? *pB + 32 : *pB);
        if (a != b)
        {
            return false;
        }
    }
    return *pA == *pB;
}

// "Key = Value" of the .seq file's lines, as Frontend::GetMainAndBonusStagesFromSeqFile reads them.
void ReadSeq()
{
    sNumDistricts = 0;
    _finddata_t findInfo;
    find_handle_t hFind = _findfirst("data\\*.seq", &findInfo);
    if (hFind == -1)
    {
        return;
    }
    char path[300];
    snprintf(path, sizeof(path), "data\\%s", findInfo.name);
    _findclose(hFind);
    FILE* pFile = fopen(path, "rt");
    if (!pFile)
    {
        return;
    }
    char line[300];
    bool main = false;
    while (fgets(line, sizeof(line), pFile))
    {
        char key[64], value[200];
        if (sscanf(line, " %63[^= ] = %199s", key, value) != 2)
        {
            continue;
        }
        if (!strcmp(key, "MainOrBonus"))
        {
            main = !strcmp(value, "MAIN") && sNumDistricts < kMaxDistricts;
            if (main)
            {
                sDistricts[sNumDistricts++] = DistrictFiles{};
            }
        }
        else if (main && !strcmp(key, "STYFile"))
        {
            snprintf(sDistricts[sNumDistricts - 1].mSty, sizeof(sDistricts[0].mSty), "data\\%s", value);
        }
        else if (main && !strcmp(key, "GMPFile"))
        {
            snprintf(sDistricts[sNumDistricts - 1].mGmp, sizeof(sDistricts[0].mGmp), "data\\%s", value);
        }
        else if (main && !strcmp(key, "SCRFile"))
        {
            snprintf(sDistricts[sNumDistricts - 1].mScr, sizeof(sDistricts[0].mScr), "data\\%s", value);
        }
    }
    fclose(pFile);
}

// A car's class in the traffic by its rating (DistributeCarsByRating), -1 if never.
s32 ClassOf(s32 rating)
{
    return rating == 99 || rating >= 30 ? -1 : rating / 10;
}

// Another district's files: its style's cars in the traffic (the CARI and RECY chunks), its script's parked cars and
// gangs' cars.
void ReadDistrict(DistrictFiles* pDistrict)
{
    pDistrict->mRead = true;
    memset(pDistrict->mClass, -1, sizeof(pDistrict->mClass));
    pDistrict->mWays[car_model_enum::COPCAR] |= kPolice; // the zones' police share, in every district
    if (FILE* pFile = fopen(pDistrict->mSty, "rb"))
    {
        std::vector<u8> cari, recy;
        bool hasRecy = false;
        u8 header[6];
        if (fread(header, 1, sizeof(header), pFile) == sizeof(header))
        {
            u8 chunk[8];
            while (fread(chunk, 1, sizeof(chunk), pFile) == sizeof(chunk))
            {
                u32 size;
                memcpy(&size, chunk + 4, sizeof(size));
                std::vector<u8>* pInto = !memcmp(chunk, "CARI", 4) ? &cari : (!memcmp(chunk, "RECY", 4) ? &recy : NULL);
                if (pInto && size < (1u << 20))
                {
                    pInto->resize(size);
                    if (size && fread(&(*pInto)[0], 1, size, pFile) != size)
                    {
                        break;
                    }
                    hasRecy = hasRecy || pInto == &recy;
                }
                else if (fseek(pFile, static_cast<long>(size), SEEK_CUR))
                {
                    break;
                }
            }
        }
        fclose(pFile);
        for (size_t p = 0; p + 15 <= cari.size();)
        {
            const u8 model = cari[p], rating = cari[p + 7], remaps = cari[p + 4];
            const size_t doorsAt = p + 14 + remaps;
            if (doorsAt >= cari.size())
            {
                break;
            }
            bool recycled = !hasRecy;
            for (size_t r = 0; r < recy.size() && recy[r] != 255 && !recycled; r++)
            {
                recycled = recy[r] == model;
            }
            pDistrict->mClass[model] = -1;
            if (recycled && ClassOf(rating) >= 0)
            {
                pDistrict->mClassSize[ClassOf(rating)] += rating % 10;
                if (rating % 10)
                {
                    pDistrict->mWays[model] |= kTraffic;
                    pDistrict->mClass[model] = static_cast<s8>(ClassOf(rating));
                    pDistrict->mWeight[model] = static_cast<u8>(rating % 10);
                }
            }
            p = doorsAt + 1 + cari[doorsAt] * 2;
        }
    }
    // The script: u16 pointers[6000], u8 data[65536], then its strings (ScriptManager::Load, LoadStringTbl): u16 the table's
    // size, each string its id, zone, type, padding (s16 each), length (u8) and text.
    if (FILE* pFile = fopen(pDistrict->mScr, "rb"))
    {
        const size_t kPointers = GTA2_COUNTOF(((ScriptManager*)0)->mBasePointers);
        const size_t kData = sizeof(((ScriptManager*)0)->mScriptData);
        std::vector<u16> pointers(kPointers);
        std::vector<u8> data(kData), strings;
        u16 stringsSize = 0;
        const bool ok = fread(&pointers[0], sizeof(u16), kPointers, pFile) == kPointers && fread(&data[0], 1, kData, pFile) == kData;
        if (ok && fread(&stringsSize, sizeof(stringsSize), 1, pFile) == 1 && stringsSize)
        {
            strings.resize(stringsSize);
            strings.resize(fread(&strings[0], 1, stringsSize, pFile));
        }
        fclose(pFile);
        const auto stringOf = [&](s32 id, char* pOut, size_t size) {
            pOut[0] = 0;
            for (size_t p = 0; p + 9 <= strings.size();)
            {
                s16 sid;
                memcpy(&sid, &strings[p], sizeof(sid));
                const size_t length = strings[p + 8];
                if (sid == id && p + 9 + length <= strings.size())
                {
                    const size_t n = length < size - 1 ? length : size - 1;
                    memcpy(pOut, &strings[p + 9], n);
                    pOut[n] = 0;
                    return;
                }
                p += 9 + length;
            }
        };
        for (size_t i = 1; ok && i < kPointers; i++)
        {
            const u32 at = pointers[i];
            if (!at || at + 0x20 > kData)
            {
                continue;
            }
            u16 type;
            memcpy(&type, &data[at + 2], sizeof(type));
            if (type == SCRCMD_MAP_ZONE_SET)
            {
                // Its zone's name is the string of the command's own index (Handle_MAP_ZONE_SET); its words the car
                // density, good, bad and police cars at 0x8, gang cars at 0x1C (SCR_MAP_ZONE_SET).
                ZoneSet set;
                stringOf(static_cast<s32>(i), set.mName, sizeof(set.mName));
                memcpy(&set.mRatios.mDensity, &data[at + 0x8], 2);
                memcpy(&set.mRatios.mGood, &data[at + 0xA], 2);
                memcpy(&set.mRatios.mBad, &data[at + 0xC], 2);
                memcpy(&set.mRatios.mPolice, &data[at + 0xE], 2);
                memcpy(&set.mRatios.mGang, &data[at + 0x1C], 2);
                pDistrict->mSets.push_back(set);
                continue;
            }
            s16 model;
            memcpy(&model, &data[at + 0x1C], sizeof(model));
            const bool parked = type == SCRCMD_PARKED_CAR_DECSET_2D || type == SCRCMD_PARKED_CAR_DECSET_3D ||
                type == SCRCMD_PARKED_CAR_DECSET_2D_STR || type == SCRCMD_PARKED_CAR_DECSET_3D_STR;
            const bool gang = type == SCRCMD_SET_GANG_INFO1 || type == SCRCMD_SET_GANG_INFO2;
            if ((parked || gang) && model >= 0 && model < kModels)
            {
                pDistrict->mWays[model] |= parked ? kParked : kGangCar;
            }
            if (parked && model >= 0 && model < kModels)
            {
                // SCR_CAR_DATA_DEC: its position (Fix16 x, y, z) at 0xC, its remap at 0x1A.
                s32 x, y;
                s16 remap;
                memcpy(&x, &data[at + 0xC], sizeof(x));
                memcpy(&y, &data[at + 0x10], sizeof(y));
                memcpy(&remap, &data[at + 0x1A], sizeof(remap));
                Fix16 fx, fy;
                fx.mValue = x;
                fy.mValue = y;
                pDistrict->mParked.push_back(Parked{model, remap, fx.ToFloat(), fy.ToFloat()});
            }
            else if (gang && model >= 0 && model < kModels)
            {
                // SCR_SET_GANG_INFO: the gang's name's string at 0x8, its arrow colour at 0xE, respect for a kill at 0xF.
                GangInfo info;
                u16 name;
                memcpy(&name, &data[at + 0x8], sizeof(name));
                stringOf(name, info.mName, sizeof(info.mName));
                info.mModel = model;
                info.mMeter = data[at + 0xE] && data[at + 0xF];
                pDistrict->mGangs.push_back(info);
            }
        }
    }
}

bool SameText(const char* pA, const char* pB)
{
    for (; *pA && *pB; pA++, pB++)
    {
        if ((*pA >= 'A' && *pA <= 'Z' ? *pA + 32 : *pA) != (*pB >= 'A' && *pB <= 'Z' ? *pB + 32 : *pB))
        {
            return false;
        }
    }
    return *pA == *pB;
}

// A district not played, its zones read from its map (PortMinimap::LoadOtherMap, which keeps its picture) and its
// information set as its script sets it at the start: as for the district played, Map_0x370's zone information
// (do_process_loaded_zone_data: one a navigation zone's name, from 1, at the defaults), MAP_ZONE_SET's on the first zone of
// its name of any kind (FindZoneIdxByName; not a navigation zone's: the information 0, outside every zone), the gangs'
// territories their gang zones (Gang_14) by name.
bool ReadyOther(s32 district)
{
    if (district == sOther)
    {
        return true;
    }
    const DistrictFiles& files = sDistricts[district];
    static PortMinimap::MapZone sZones[1024];
    const s32 count = files.mGmp[0] ? PortMinimap::LoadOtherMap(files.mGmp, files.mSty, sZones, 1024) : -1;
    if (count < 0)
    {
        return false;
    }
    sOther = district;
    std::vector<s16> infoOf(static_cast<size_t>(count), 0);
    sOtherRatios.assign(1, kDefaultRatios);
    const auto nav = [](u8 type) { return type == Information_10 || type == Navigation_1 || type == Local_Navigation_15; };
    for (s32 i = 0; i < count; i++)
    {
        if (!nav(sZones[i].mType))
        {
            continue;
        }
        for (s32 j = 0; j < i && !infoOf[i]; j++)
        {
            if (nav(sZones[j].mType) && !strcmp(sZones[i].mName, sZones[j].mName))
            {
                infoOf[i] = infoOf[j];
            }
        }
        if (!infoOf[i])
        {
            infoOf[i] = static_cast<s16>(sOtherRatios.size());
            sOtherRatios.push_back(kDefaultRatios);
        }
    }
    for (const ZoneSet& set : files.mSets)
    {
        for (s32 i = 0; i < count; i++)
        {
            if (SameText(sZones[i].mName, set.mName))
            {
                Ratios& r = sOtherRatios[static_cast<size_t>(infoOf[i])];
                const u16 kKeep = 0xFFFF;
                r.mDensity = set.mRatios.mDensity != kKeep ? set.mRatios.mDensity : r.mDensity;
                r.mGood = set.mRatios.mGood != kKeep ? set.mRatios.mGood : r.mGood;
                r.mBad = set.mRatios.mBad != kKeep ? set.mRatios.mBad : r.mBad;
                r.mPolice = set.mRatios.mPolice != kKeep ? set.mRatios.mPolice : r.mPolice;
                r.mGang = set.mRatios.mGang != kKeep ? set.mRatios.mGang : r.mGang;
                break;
            }
        }
    }
    sOtherGangCars.clear();
    for (s32 y = 0; y < kBlocks; y++)
    {
        for (s32 x = 0; x < kBlocks; x++)
        {
            sOtherInfo[y][x] = -1;
            sOtherGang[y][x] = -1;
        }
    }
    for (s32 i = count - 1; i >= 0; i--)
    {
        const PortMinimap::MapZone& zone = sZones[i];
        s32 gang = -1;
        for (size_t g = 0; zone.mType == Gang_14 && g < files.mGangs.size() && gang < 0; g++)
        {
            if (files.mGangs[g].mMeter && SameText(files.mGangs[g].mName, zone.mName))
            {
                gang = static_cast<s32>(sOtherGangCars.size());
                sOtherGangCars.push_back(files.mGangs[g].mModel);
            }
        }
        if (!nav(zone.mType) && gang < 0)
        {
            continue;
        }
        for (s32 y = zone.mY; y < zone.mY + zone.mH && y < kBlocks; y++)
        {
            for (s32 x = zone.mX; x < zone.mX + zone.mW && x < kBlocks; x++)
            {
                if (gang >= 0)
                {
                    sOtherGang[y][x] = static_cast<s8>(gang);
                }
                else
                {
                    sOtherInfo[y][x] = infoOf[i];
                }
            }
        }
    }
    return true;
}

// The district played's zones: each block's information as GetZoneInfoAt finds it (the first navigation zone with the
// block, its information; outside all, the first information), and the gangs' territories (GangPool: the gang zones of
// the gangs the respect meters show).
void ReadZones()
{
    for (s32 y = 0; y < kBlocks; y++)
    {
        for (s32 x = 0; x < kBlocks; x++)
        {
            // Outside every navigation zone the game takes the map's first information (car density 500, never set by
            // the scripts); in the three districts that is only the map's last row and column, off the land: left out.
            sInfoAt[y][x] = -1;
            sGangAt[y][x] = -1;
        }
    }
    sGangs.clear();
    if (!gMap_0x370 || !gMap_0x370->mpZones)
    {
        return;
    }
    const s32 count = gMap_0x370->mpZones->mNumZones;
    // Back from the last zone, so that the first with a block has it.
    for (s32 i = count - 1; i >= 0; i--)
    {
        const gmp_map_zone* pZone = gMap_0x370->GetZone(static_cast<u16>(i));
        if (!pZone)
        {
            continue;
        }
        const bool nav = pZone->mZoneType == Information_10 || pZone->mZoneType == Navigation_1 || pZone->mZoneType == Local_Navigation_15;
        s32 gang = -1;
        if (pZone->mZoneType == Gang_14 && gGangPool_CA8)
        {
            Gang* pGang = gGangPool_CA8->FindGangByName(pZone->mName);
            if (pGang && pGang->mUsed && pGang->HasKillRespectChange() && pGang->mArrowColour)
            {
                size_t g = 0;
                while (g < sGangs.size() && sGangs[g] != pGang)
                {
                    g++;
                }
                if (g == sGangs.size())
                {
                    sGangs.push_back(pGang);
                }
                gang = static_cast<s32>(g);
            }
        }
        if (!nav && gang < 0)
        {
            continue;
        }
        const s16 info = nav ? (gMap_0x370->mpZoneArray[i] ? static_cast<s16>(gMap_0x370->mpZoneArray[i]) : -1) : 0;
        for (s32 y = pZone->mY; y < pZone->mY + pZone->mH && y < kBlocks; y++)
        {
            for (s32 x = pZone->mX; x < pZone->mX + pZone->mW && x < kBlocks; x++)
            {
                if (nav)
                {
                    sInfoAt[y][x] = info;
                }
                else
                {
                    sGangAt[y][x] = static_cast<s8>(gang);
                }
            }
        }
    }
}

// The district played's script: its parked cars and its gangs' cars.
void ReadScript()
{
    sParked.clear();
    if (!gScriptManager)
    {
        return;
    }
    for (u32 i = 1; i < GTA2_COUNTOF(gScriptManager->mBasePointers); i++)
    {
        const SCR_CMD_HEADER* pCmd = gScriptManager->GetBasePointer(static_cast<u16>(i));
        if (!pCmd)
        {
            continue;
        }
        if (pCmd->mType == SCRCMD_PARKED_CAR_DECSET_2D || pCmd->mType == SCRCMD_PARKED_CAR_DECSET_3D ||
            pCmd->mType == SCRCMD_PARKED_CAR_DECSET_2D_STR || pCmd->mType == SCRCMD_PARKED_CAR_DECSET_3D_STR)
        {
            const SCR_CAR_DATA_DEC* pCar = static_cast<const SCR_CAR_DATA_DEC*>(pCmd);
            if (pCar->mCarId >= 0 && pCar->mCarId < kModels)
            {
                sParked.push_back(Parked{pCar->mCarId, pCar->mRemap, pCar->mPos.x.ToFloat(), pCar->mPos.y.ToFloat()});
            }
        }
    }
}

// The share of the traffic the car is where the player is (SelectTrafficCarModel), by the zone's information there and the
// gang whose territory it is.
// By the zone's information, the car's class in the traffic (-1 none), its weight in that class's list and the list's
// length, and the model of the gang's car where it is a gang's territory (-1 none).
f32 ShareOf(s32 model, s32 cls, s32 weight, s32 classSize, const Ratios& z, s32 gangModel)
{
    if (!z.mDensity)
    {
        return 0;
    }
    f32 share = 0;
    if (cls >= 0 && classSize > 0)
    {
        const s32 average = 1000 - z.mGood - z.mBad - z.mPolice - z.mGang;
        const s32 ratio = cls == 2 ? z.mGood : (cls == 0 ? z.mBad : (average > 0 ? average : 0));
        share += ratio / 1000.0f * weight / classSize;
    }
    if (model == car_model_enum::COPCAR)
    {
        share += z.mPolice / 1000.0f;
    }
    if (gangModel >= 0 && gangModel == model)
    {
        share += z.mGang / 1000.0f;
    }
    return share > 1.0f ? 1.0f : share;
}

f32 Share(const Car& car, s16 info, s8 gang)
{
    if (info < 0 || !gMap_0x370->mpZoneInfo)
    {
        return 0;
    }
    const gmp_zone_info& z = gMap_0x370->mpZoneInfo[info];
    const Ratios ratios = {static_cast<u16>(z.mCarDensity), static_cast<u16>(z.mGoodcarRatio), static_cast<u16>(z.mBadcarRatio),
                           static_cast<u16>(z.mPolicecarRatio), static_cast<u16>(z.mGangcarRatio)};
    const bool suppressed = gCarManager_6C && gCarManager_6C->mSuppressedModel == car.mModel;
    return ShareOf(car.mModel, suppressed ? -1 : car.mClass, car.mWeight, car.mClassSize, ratios,
                   gang >= 0 ? static_cast<s32>(sGangs[gang]->mGangCarModel) : -1);
}

// In a district not played, read (ReadyOther).
f32 OtherShareAt(const Car& car, s32 x, s32 y)
{
    const s16 info = sOtherInfo[y][x];
    if (info < 0)
    {
        return 0;
    }
    const DistrictFiles& files = sDistricts[sOther];
    const s8 gang = sOtherGang[y][x];
    return ShareOf(car.mModel, files.mClass[car.mModel], files.mWeight[car.mModel], files.mClassSize[files.mClass[car.mModel] >= 0 ? files.mClass[car.mModel] : 0],
                   sOtherRatios[static_cast<size_t>(info)], gang >= 0 ? sOtherGangCars[static_cast<size_t>(gang)] : -1);
}

f32 ShareAt(const Car& car, s32 x, s32 y)
{
    return Share(car, sInfoAt[y][x], sGangAt[y][x]);
}

// The information and gang pairs the blocks have, each once.
std::vector<std::pair<s16, s8>> sPairs;

void FindPairs()
{
    sPairs.clear();
    static bool seen[257][128];
    memset(seen, 0, sizeof(seen));
    for (s32 y = 0; y < kBlocks; y++)
    {
        for (s32 x = 0; x < kBlocks; x++)
        {
            const s16 info = sInfoAt[y][x];
            const s8 gang = sGangAt[y][x];
            if (info >= 0 && info < 256 && !seen[info][gang + 1])
            {
                seen[info][gang + 1] = true;
                sPairs.push_back(std::make_pair(info, gang));
            }
        }
    }
}

// The text's codes past 127 are glyphs (TextTable::RemapExtendedChar): back to the language's code page for the order of
// its alphabet (Windows-1251's Cyrillic from 0xC0 in order, Latin-1's accented letters).
u16 sAlphabet[256];

void ReadAlphabet()
{
    for (s32 g = 0; g < 256; g++)
    {
        sAlphabet[g] = static_cast<u16>(g);
    }
    for (s32 c = 255; c >= 128 && gText_0x14; c--)
    {
        const u16 g = gText_0x14->RemapExtendedChar(static_cast<u16>(c));
        if (g >= 128 && g < 256)
        {
            sAlphabet[g] = static_cast<u16>(c);
        }
    }
}

int CompareNames(const wchar_t* pA, const wchar_t* pB)
{
    for (;; pA++, pB++)
    {
        const u16 a = *pA < 256 ? sAlphabet[*pA] : *pA, b = *pB < 256 ? sAlphabet[*pB] : *pB;
        if (a != b || !a)
        {
            return a - b;
        }
    }
}

int CompareCars(const void* pA, const void* pB)
{
    const Car& a = *static_cast<const Car*>(pA);
    const Car& b = *static_cast<const Car*>(pB);
    return CompareNames(sNames[a.mModel], sNames[b.mModel]);
}
} // namespace

bool Refresh()
{
    sNumCars = 0;
    if (!gGtx_0x106C || !gMap_0x370 || !gScriptManager || !gCarManager_6C || IsNetworkGame())
    {
        return false;
    }
    if (sNumDistricts < 0)
    {
        ReadSeq();
    }
    sDistrict = -1;
    for (s32 d = 0; d < sNumDistricts; d++)
    {
        if (SameName(sDistricts[d].mScr, gGameSession.GetScriptName()))
        {
            sDistrict = d;
        }
        else if (!sDistricts[d].mRead)
        {
            ReadDistrict(&sDistricts[d]);
        }
    }
    ReadZones();
    FindPairs();
    ReadScript();

    // The traffic's lists as DistributeCarsByRating makes them.
    s32 classSize[3] = {0, 0, 0};
    for (s32 m = 0; m < kModels; m++)
    {
        if (gGtx_0x106C->does_car_exist(static_cast<u8>(m)) && gGtx_0x106C->IsCarModelInRecycleList(static_cast<u8>(m)))
        {
            const car_info* pInfo = gGtx_0x106C->get_car_info_5AA3B0(static_cast<u8>(m));
            const s32 c = ClassOf(pInfo->rating);
            classSize[c >= 0 ? c : 0] += c >= 0 ? pInfo->rating % 10 : 0;
        }
    }
    for (s32 m = 0; m < kModels; m++)
    {
        if (!gGtx_0x106C->does_car_exist(static_cast<u8>(m)) || !Listed(m))
        {
            continue;
        }
        char key[16];
        snprintf(key, sizeof(key), "car%d", m);
        if (!gText_0x14 || !gText_0x14->KeyExists(key))
        {
            continue;
        }
        wcsncpy(sNames[m], gText_0x14->Find(key), kNameSize - 1);
        sNames[m][kNameSize - 1] = 0;
        gText_0x14->StrToUpper(sNames[m]);

        Car& car = sCars[sNumCars];
        car = Car{};
        car.mModel = m;
        car.mClass = -1;
        const car_info* pInfo = gGtx_0x106C->get_car_info_5AA3B0(static_cast<u8>(m));
        if (gGtx_0x106C->IsCarModelInRecycleList(static_cast<u8>(m)) && ClassOf(pInfo->rating) >= 0 && pInfo->rating % 10)
        {
            car.mClass = ClassOf(pInfo->rating);
            car.mWeight = pInfo->rating % 10;
            car.mClassSize = classSize[car.mClass];
            car.mHere |= kTraffic;
        }
        if (m == car_model_enum::COPCAR)
        {
            car.mHere |= kPolice;
        }
        for (Gang* pGang : sGangs)
        {
            if (static_cast<s32>(pGang->mGangCarModel) == m)
            {
                car.mHere |= kGangCar;
                car.mpGang = pGang;
            }
        }
        for (const Parked& parked : sParked)
        {
            car.mParked += parked.mModel == m;
        }
        car.mHere |= car.mParked ? kParked : 0;
        // Its colours: the gang's, the script's most used for it parked, else the traffic's first.
        for (s32 r = 0; r < pInfo->num_remaps && car.mNumColours < 15; r++)
        {
            car.mColours[car.mNumColours++] = pInfo->remap[r];
        }
        car.mColours[car.mNumColours++] = -1;
        car.mRemap = pInfo->num_remaps ? pInfo->remap[0] : -1;
        car.mGangIcon = -1;
        if (car.mpGang)
        {
            const u8 remap = static_cast<u8>(car.mpGang->mGangCarRemap);
            car.mRemap = remap == 0xFF ? -1 : remap;
            car.mGangIcon = car.mpGang->mArrowColour;
        }
        else if (car.mParked && !(car.mHere & kTraffic))
        {
            // The script's remap only takes on a car with remaps (Car::SetCarRemap, car_info::has_remaps); else it keeps
            // its own colours.
            car.mRemap = -1;
            s32 most = 0;
            for (const Parked& a : sParked)
            {
                s32 n = 0;
                for (const Parked& b : sParked)
                {
                    n += a.mModel == m && b.mModel == m && b.mRemap == a.mRemap;
                }
                if (n > most && pInfo->num_remaps > 1 && a.mRemap >= 0)
                {
                    most = n;
                    car.mRemap = a.mRemap;
                }
            }
        }
        sNumCars++;
    }
    // Where each is most of the traffic; the districts.
    for (s32 i = 0; i < sNumCars; i++)
    {
        Car& car = sCars[i];
        for (const auto& pair : sPairs)
        {
            const f32 share = Share(car, pair.first, pair.second);
            car.mBest = share > car.mBest ? share : car.mBest;
        }
        for (s32 d = 0; d < sNumDistricts; d++)
        {
            const u32 ways = d == sDistrict ? car.mHere : sDistricts[d].mWays[car.mModel];
            car.mDistricts |= ways ? 1u << d : 0;
        }
    }
    // The jobs that ask for each.
    static s32 sCarOf[kModels];
    for (s32 m = 0; m < kModels; m++)
    {
        sCarOf[m] = -1;
    }
    for (s32 i = 0; i < sNumCars; i++)
    {
        sCarOf[sCars[i].mModel] = i;
    }
    for (s32 j = 0; j < PortJobs::Count(); j++)
    {
        bool wanted[kModels];
        PortJobs::WantedModels(j, wanted);
        for (s32 m = 0; m < kModels; m++)
        {
            Car* pCar = wanted[m] && sCarOf[m] >= 0 ? &sCars[sCarOf[m]] : NULL;
            if (pCar && pCar->mNumJobs < static_cast<s32>(GTA2_COUNTOF(pCar->mJobs)))
            {
                pCar->mJobs[pCar->mNumJobs++] = j;
            }
        }
    }
    ReadAlphabet();
    qsort(sCars, static_cast<size_t>(sNumCars), sizeof(Car), CompareCars);
    return sNumCars > 0;
}

s32 Count()
{
    return sNumCars;
}

const Car& Get(s32 car)
{
    return sCars[car];
}

bool Name(s32 car, wchar_t* pOut, s32 size)
{
    if (car < 0 || car >= sNumCars || size < 2)
    {
        return false;
    }
    wcsncpy(pOut, sNames[sCars[car].mModel], size - 1);
    pOut[size - 1] = 0;
    return pOut[0] != 0;
}

s32 NumDistricts()
{
    return sNumDistricts > 0 ? sNumDistricts : 0;
}

s32 District()
{
    return sDistrict;
}

const wchar_t* DistrictName(s32 district)
{
    static const wchar_t* const kNames[kMaxDistricts] = {L"DOWNTOWN", L"RESIDENTIAL", L"INDUSTRIAL"};
    return district >= 0 && district < kMaxDistricts ? kNames[district] : L"";
}

s32 ParkedAt(s32 car, s32 district, f32 (*pXy)[2], s32 max)
{
    s32 n = 0;
    const bool other = district >= 0 && district < sNumDistricts && district != sDistrict;
    for (const Parked& parked : other ? sDistricts[district].mParked : sParked)
    {
        if (car >= 0 && car < sNumCars && parked.mModel == sCars[car].mModel && n < max)
        {
            pXy[n][0] = parked.mX;
            pXy[n][1] = parked.mY;
            n++;
        }
    }
    return n;
}

s32 Areas(s32 car, s32 district, f32 (*pRects)[5], s32 max)
{
    const bool other = district >= 0 && district < sNumDistricts && district != sDistrict;
    if (car < 0 || car >= sNumCars ||
        !((other ? sDistricts[district].mWays[sCars[car].mModel] : sCars[car].mHere) & (kTraffic | kPolice | kGangCar)) ||
        (other && !ReadyOther(district)))
    {
        return 0;
    }
    const auto shareAt = [&](s32 x, s32 y) { return other ? OtherShareAt(sCars[car], x, y) : ShareAt(sCars[car], x, y); };
    // Each row's runs of one share, joined to the same run of the row above.
    struct Open
    {
        s32 mLeft, mRight, mTop;
        f32 mShare;
        bool mSeen;
    };
    std::vector<Open> open, next;
    s32 n = 0;
    const auto close = [&](const Open& o, s32 bottom) {
        if (n < max)
        {
            pRects[n][0] = static_cast<f32>(o.mLeft);
            pRects[n][1] = static_cast<f32>(o.mTop);
            pRects[n][2] = static_cast<f32>(o.mRight);
            pRects[n][3] = static_cast<f32>(bottom);
            pRects[n][4] = o.mShare;
            n++;
        }
    };
    for (s32 y = 0; y <= kBlocks; y++)
    {
        next.clear();
        for (Open& o : open)
        {
            o.mSeen = false;
        }
        for (s32 x = 0; y < kBlocks && x < kBlocks;)
        {
            const f32 share = shareAt(x, y);
            s32 end = x + 1;
            while (end < kBlocks && shareAt(end, y) == share)
            {
                end++;
            }
            if (share > 0)
            {
                bool joined = false;
                for (Open& o : open)
                {
                    if (!o.mSeen && o.mLeft == x && o.mRight == end && o.mShare == share)
                    {
                        o.mSeen = joined = true;
                        next.push_back(o);
                        break;
                    }
                }
                if (!joined)
                {
                    next.push_back(Open{x, end, y, share, true});
                }
            }
            x = end;
        }
        for (const Open& o : open)
        {
            if (!o.mSeen)
            {
                close(o, y);
            }
        }
        open.swap(next);
    }
    return n;
}

u32 WaysIn(s32 car, s32 district, s32* pClass, s32* pWeight, s32* pSize)
{
    *pClass = -1;
    *pWeight = *pSize = 0;
    if (car < 0 || car >= sNumCars || district < 0 || district >= sNumDistricts)
    {
        return 0;
    }
    const Car& c = sCars[car];
    if (district == sDistrict)
    {
        *pClass = c.mClass;
        *pWeight = c.mWeight;
        *pSize = c.mClassSize;
        return c.mHere;
    }
    const DistrictFiles& files = sDistricts[district];
    *pClass = files.mClass[c.mModel];
    *pWeight = *pClass >= 0 ? files.mWeight[c.mModel] : 0;
    *pSize = *pClass >= 0 ? files.mClassSize[*pClass] : 0;
    return files.mWays[c.mModel];
}

bool Target(s32 car, f32* pX, f32* pY)
{
    if (car < 0 || car >= sNumCars || !gGame_0x40 || !gGame_0x40->mLocalPlayer)
    {
        return false;
    }
    u8 px, py, pz;
    gGame_0x40->mLocalPlayer->GetPosU8(px, py, pz);
    const auto distance = [&](f32 x, f32 y) { return (x - px) * (x - px) + (y - py) * (y - py); };
    f32 best = -1;
    for (const Parked& parked : sParked)
    {
        if (parked.mModel == sCars[car].mModel && (best < 0 || distance(parked.mX, parked.mY) < best))
        {
            best = distance(parked.mX, parked.mY);
            *pX = parked.mX;
            *pY = parked.mY;
        }
    }
    if (best >= 0 || sCars[car].mBest <= 0)
    {
        return best >= 0;
    }
    for (s32 y = 0; y < kBlocks; y++)
    {
        for (s32 x = 0; x < kBlocks; x++)
        {
            const f32 cx = x + 0.5f, cy = y + 0.5f;
            if (ShareAt(sCars[car], x, y) >= sCars[car].mBest && (best < 0 || distance(cx, cy) < best))
            {
                best = distance(cx, cy);
                *pX = cx;
                *pY = cy;
            }
        }
    }
    return best >= 0;
}

bool Suppressed(s32 car)
{
    return car >= 0 && car < sNumCars && gCarManager_6C && gCarManager_6C->mSuppressedModel == sCars[car].mModel;
}
} // namespace PortCars

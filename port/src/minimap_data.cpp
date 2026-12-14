// What the minimap and the MAP show, read from the level: the map's picture from its blocks and lid tiles, the pins,
// the gangs' territories and colours, the districts' names, and the waypoint.
#include "minimap.hpp"
#include "minimap_internal.hpp"
#if defined(GTA2_PORT_SDL)
#include "Cranes.hpp"
#include "car_shop_type.hpp"
#include "Game.hpp"
#include "Gang.hpp"
#include "Hud.hpp"
#include "ObjectPool.hpp"
#include "Ped.hpp"
#include "Player.hpp"
#include "ScriptManager.hpp"
#include "ScriptThread.hpp"
#include "TextTable.hpp"
#include "block_face.hpp"
#include "enums.hpp"
#include "explored.hpp"
#include "gtx_0x106C.hpp"
#include "map_0x370.hpp"
#include "png.hpp"
#include "sprite.hpp"
#include "winmain.hpp"
#include <math.h>
#include <string.h>
#include <algorithm>
#include <array>
#include <SDL3/SDL.h>
#endif

namespace PortMinimap
{
#if defined(GTA2_PORT_SDL)
namespace
{
// The markers, pins and frames: original art from port/docs/minimap/assets (tools/make_all.py, tools/fullmap.py,
// tools/make_frames.py, tools/make_buttons.py), at 1x and 2x.
const unsigned char kScannerFrame1x[] = {
#embed "../resources/minimap/scanner_frame_1x.png"
};
const unsigned char kScannerFrame2x[] = {
#embed "../resources/minimap/scanner_frame_2x.png"
};
const unsigned char kScannerGlass1x[] = {
#embed "../resources/minimap/scanner_glass_1x.png"
};
const unsigned char kScannerGlass2x[] = {
#embed "../resources/minimap/scanner_glass_2x.png"
};
const unsigned char kScannerLampGang1x[] = {
#embed "../resources/minimap/scanner_lamp_gang_1x.png"
};
const unsigned char kScannerLampGang2x[] = {
#embed "../resources/minimap/scanner_lamp_gang_2x.png"
};
const unsigned char kScannerLampHostile1x[] = {
#embed "../resources/minimap/scanner_lamp_hostile_1x.png"
};
const unsigned char kScannerLampHostile2x[] = {
#embed "../resources/minimap/scanner_lamp_hostile_2x.png"
};
const unsigned char kRadarFrame1x[] = {
#embed "../resources/minimap/radar_frame_1x.png"
};
const unsigned char kRadarFrame2x[] = {
#embed "../resources/minimap/radar_frame_2x.png"
};
const unsigned char kArrow1x[] = {
#embed "../resources/minimap/player_arrow_1x.png"
};
const unsigned char kArrow2x[] = {
#embed "../resources/minimap/player_arrow_2x.png"
};
const unsigned char kBlip1x[] = {
#embed "../resources/minimap/blip_1x.png"
};
const unsigned char kBlip2x[] = {
#embed "../resources/minimap/blip_2x.png"
};
const unsigned char kSave1x[] = {
#embed "../resources/minimap/save_1x.png"
};
const unsigned char kSave2x[] = {
#embed "../resources/minimap/save_2x.png"
};
const unsigned char kGarage1x[] = {
#embed "../resources/minimap/garage_1x.png"
};
const unsigned char kGarage2x[] = {
#embed "../resources/minimap/garage_2x.png"
};
const unsigned char kResprayShop1x[] = {
#embed "../resources/minimap/respray_1x.png"
};
const unsigned char kResprayShop2x[] = {
#embed "../resources/minimap/respray_2x.png"
};
const unsigned char kBombShop1x[] = {
#embed "../resources/minimap/bomb_shop_1x.png"
};
const unsigned char kBombShop2x[] = {
#embed "../resources/minimap/bomb_shop_2x.png"
};
const unsigned char kGunShop1x[] = {
#embed "../resources/minimap/gun_shop_1x.png"
};
const unsigned char kGunShop2x[] = {
#embed "../resources/minimap/gun_shop_2x.png"
};
const unsigned char kOilShop1x[] = {
#embed "../resources/minimap/oil_shop_1x.png"
};
const unsigned char kOilShop2x[] = {
#embed "../resources/minimap/oil_shop_2x.png"
};
const unsigned char kMineShop1x[] = {
#embed "../resources/minimap/mine_shop_1x.png"
};
const unsigned char kMineShop2x[] = {
#embed "../resources/minimap/mine_shop_2x.png"
};
const unsigned char kStation1x[] = {
#embed "../resources/minimap/station_1x.png"
};
const unsigned char kStation2x[] = {
#embed "../resources/minimap/station_2x.png"
};
const unsigned char kCrane1x[] = {
#embed "../resources/minimap/crane_1x.png"
};
const unsigned char kCrane2x[] = {
#embed "../resources/minimap/crane_2x.png"
};
const unsigned char kPhoneGreen1x[] = {
#embed "../resources/minimap/phone_green_1x.png"
};
const unsigned char kPhoneGreen2x[] = {
#embed "../resources/minimap/phone_green_2x.png"
};
const unsigned char kPhoneYellow1x[] = {
#embed "../resources/minimap/phone_yellow_1x.png"
};
const unsigned char kPhoneYellow2x[] = {
#embed "../resources/minimap/phone_yellow_2x.png"
};
const unsigned char kPhoneRed1x[] = {
#embed "../resources/minimap/phone_red_1x.png"
};
const unsigned char kPhoneRed2x[] = {
#embed "../resources/minimap/phone_red_2x.png"
};
const unsigned char kPhoneInfo1x[] = {
#embed "../resources/minimap/phone_info_1x.png"
};
const unsigned char kPhoneInfo2x[] = {
#embed "../resources/minimap/phone_info_2x.png"
};
const unsigned char kWaypoint1x[] = {
#embed "../resources/minimap/waypoint_1x.png"
};
const unsigned char kWaypoint2x[] = {
#embed "../resources/minimap/waypoint_2x.png"
};
const unsigned char kZoomIn1x[] = {
#embed "../resources/minimap/button_plus_1x.png"
};
const unsigned char kZoomIn2x[] = {
#embed "../resources/minimap/button_plus_2x.png"
};
const unsigned char kZoomOut1x[] = {
#embed "../resources/minimap/button_minus_1x.png"
};
const unsigned char kZoomOut2x[] = {
#embed "../resources/minimap/button_minus_2x.png"
};
const unsigned char kButton1x[] = {
#embed "../resources/minimap/button_blank_1x.png"
};
const unsigned char kButton2x[] = {
#embed "../resources/minimap/button_blank_2x.png"
};

struct Art
{
    template <size_t N1, size_t N2>
    Art(Slot slot, const unsigned char (&png1x)[N1], const unsigned char (&png2x)[N2]) : mSlot(slot), mPng{png1x, png2x}, mSize{N1, N2}
    {
    }
    Slot mSlot;
    const unsigned char* mPng[2];
    size_t mSize[2];
};
const Art kArt[] = {
    {kScannerFrameSlot, kScannerFrame1x, kScannerFrame2x},
    {kScannerGlassSlot, kScannerGlass1x, kScannerGlass2x},
    {kScannerLampGangSlot, kScannerLampGang1x, kScannerLampGang2x},
    {kScannerLampHostileSlot, kScannerLampHostile1x, kScannerLampHostile2x},
    {kRadarFrameSlot, kRadarFrame1x, kRadarFrame2x},
    {kArrowSlot, kArrow1x, kArrow2x},
    {kGreyBlipSlot, kBlip1x, kBlip2x},
    {kSaveSlot, kSave1x, kSave2x},
    {kGarageSlot, kGarage1x, kGarage2x},
    {kResprayShopSlot, kResprayShop1x, kResprayShop2x},
    {kBombShopSlot, kBombShop1x, kBombShop2x},
    {kGunShopSlot, kGunShop1x, kGunShop2x},
    {kOilShopSlot, kOilShop1x, kOilShop2x},
    {kMineShopSlot, kMineShop1x, kMineShop2x},
    {kStationSlot, kStation1x, kStation2x},
    {kCraneSlot, kCrane1x, kCrane2x},
    {kPhoneGreenSlot, kPhoneGreen1x, kPhoneGreen2x},
    {kPhoneYellowSlot, kPhoneYellow1x, kPhoneYellow2x},
    {kPhoneRedSlot, kPhoneRed1x, kPhoneRed2x},
    {kPhoneInfoSlot, kPhoneInfo1x, kPhoneInfo2x},
    {kWaypointSlot, kWaypoint1x, kWaypoint2x},
    {kZoomInSlot, kZoomIn1x, kZoomIn2x},
    {kZoomOutSlot, kZoomOut1x, kZoomOut2x},
    {kButtonSlot, kButton1x, kButton2x},
};
bool sLoaded;
bool sLoadedOk;

const s32 kLevels = 8;
// Tiles a style has (gtx_0x106C::InitTileMapping): a lid's tile above them is no picture. 1023 marks a diagonal block's
// three-sided lid (MapRenderer::DrawTriangularDiagonal); read as a tile, it would be past the style's tiles.
const s32 kStyleTiles = 992;

// The level's map, art and districts ready (Reset).
bool sBuilt;

// Logic steps until the pins are looked for again: the cranes and the gangs' respect come with the level's script,
// after the map loads.
s32 sPinCountdown;
const s32 kPinRefreshSteps = 60;

const f32 kWaypointReached = 3.0f;

// Per lid tile, -1 until worked out: the share of its texels that are see-through (colour 0), and its colour in 4x4
// cells (RGB, 0 to 1). Tiles live four to a 256 texel wide row (gtx_0x106C::get_tile), their palette is the tile's
// (palette_types_enum::tiles_1), a physical palette's colours 64 palettes apart (gtx_0x106C::GetPalData), BGRA.
f32 sTileClear[kStyleTiles];
f32 sTileCells[kStyleTiles][kTexelsPerBlock][kTexelsPerBlock][3];

void ReadTile(s32 tile)
{
    if (sTileClear[tile] >= 0.0f)
    {
        return;
    }
    const u8* pTexels = gGtx_0x106C->get_tile(static_cast<u16>(tile));
    const s16 palette = gGtx_0x106C->GetTruePalette(palette_types_enum::tiles_1, static_cast<s16>(tile));
    const u8* pPalette = gGtx_0x106C->GetPalData(gGtx_0x106C->get_phys_pal(palette));
    const s32 cell = 64 / kTexelsPerBlock;
    s32 clear = 0;
    for (s32 cy = 0; cy < kTexelsPerBlock; cy++)
    {
        for (s32 cx = 0; cx < kTexelsPerBlock; cx++)
        {
            u32 sum[3] = {0, 0, 0}; // integer sums, as reG2's: the same values, no float adds
            s32 n = 0;
            for (s32 y = cy * cell; y < (cy + 1) * cell; y++)
            {
                for (s32 x = cx * cell; x < (cx + 1) * cell; x++)
                {
                    const u8 index = pTexels[y * 256 + x];
                    if (!index)
                    {
                        clear++;
                        continue;
                    }
                    const u8* pColour = pPalette + index * 256;
                    sum[0] += pColour[2];
                    sum[1] += pColour[1];
                    sum[2] += pColour[0];
                    n++;
                }
            }
            for (s32 k = 0; k < 3; k++)
            {
                sTileCells[tile][cy][cx][k] = n ? sum[k] / (n * 255.0f) : 0.0f;
            }
        }
    }
    sTileClear[tile] = clear / 4096.0f;
}

// The top lid of a column: its level (1 and 2 the ground, 3 up roofs) and face word. A mostly see-through lid above
// the ground lets the one below show, as for tree tops and wires (render_map.py), and so does a lid without a tile.
bool TopLid(s32 x, s32 y, s32* pHeight, u16* pLid)
{
    // Its column's blocks, as Map_0x370::GetBlockOrNull finds them, read once (from reG2).
    gmp_compressed_map_32* pDmap = gMap_0x370->mpDmap;
    const gmp_col_info* pCol = reinterpret_cast<const gmp_col_info*>(&pDmap->mpColumn[*pDmap->get_base(y, x)]);
    for (s32 z = (pCol->mHeight < kLevels ? pCol->mHeight : kLevels) - 1; z >= pCol->mOffset; z--)
    {
        const gmp_block_info* pBlock = &pDmap->mBlock[pCol->mBlockd[z - pCol->mOffset]];
        const s32 tile = pBlock->mLid & block_face::tile_idx_mask;
        if (!tile || tile >= kStyleTiles)
        {
            continue;
        }
        ReadTile(tile);
        if (z > 0 && sTileClear[tile] > 0.6f)
        {
            continue;
        }
        *pHeight = z;
        *pLid = pBlock->mLid;
        return true;
    }
    return false;
}

// Where the level is played: the bounds of its largest stretch of land, without the bits of land out at sea.
f32 sLand[4];

void FindLand(const bool (*pWater)[kMapBlocks], f32* pLand)
{
    static s32 sRegion[kMapBlocks][kMapBlocks]; // 0 water or not yet reached, else the region's number
    memset(sRegion, 0, sizeof(sRegion));
    std::vector<s32> stack;
    s32 regions = 0, best = 0;
    pLand[0] = pLand[1] = 0;
    pLand[2] = pLand[3] = static_cast<f32>(kMapBlocks);
    for (s32 start = 0; start < kMapBlocks * kMapBlocks; start++)
    {
        if (pWater[start / kMapBlocks][start % kMapBlocks] || sRegion[start / kMapBlocks][start % kMapBlocks])
        {
            continue;
        }
        s32 size = 0, l = kMapBlocks, t = kMapBlocks, r = 0, b = 0;
        sRegion[start / kMapBlocks][start % kMapBlocks] = ++regions;
        stack.assign(1, start);
        while (!stack.empty())
        {
            const s32 x = stack.back() % kMapBlocks, y = stack.back() / kMapBlocks;
            stack.pop_back();
            size++;
            l = x < l ? x : l;
            t = y < t ? y : t;
            r = x + 1 > r ? x + 1 : r;
            b = y + 1 > b ? y + 1 : b;
            const s32 next[4][2] = {{x - 1, y}, {x + 1, y}, {x, y - 1}, {x, y + 1}};
            for (const auto& n : next)
            {
                if (n[0] >= 0 && n[1] >= 0 && n[0] < kMapBlocks && n[1] < kMapBlocks && !pWater[n[1]][n[0]] && !sRegion[n[1]][n[0]])
                {
                    sRegion[n[1]][n[0]] = regions;
                    stack.push_back(n[1] * kMapBlocks + n[0]);
                }
            }
        }
        if (size > best)
        {
            best = size;
            pLand[0] = static_cast<f32>(l);
            pLand[1] = static_cast<f32>(t);
            pLand[2] = static_cast<f32>(r);
            pLand[3] = static_cast<f32>(b);
        }
    }
}

// A lid's shade on the map: roofs lighter as they rise, a shadow to the bottom right of what stands higher
// (render_map.py's shading), brighter than the lids' own colours, which are dark at this size.
f32 LidShade(const s8 (*pHeight)[kMapBlocks], s32 x, s32 y)
{
    const auto heightAt = [&](s32 hx, s32 hy) {
        hx = hx < 0 ? 0 : (hx >= kMapBlocks ? kMapBlocks - 1 : hx);
        hy = hy < 0 ? 0 : (hy >= kMapBlocks ? kMapBlocks - 1 : hy);
        return static_cast<f32>(pHeight[hy][hx] < 0 ? 0 : pHeight[hy][hx]);
    };
    const f32 h = heightAt(x, y);
    f32 cast = 0.0f;
    for (s32 k = 1; k <= 2; k++)
    {
        cast = MaxF(cast, MinF(MaxF(heightAt(x - k, y - k) - h, 0.0f), 3.0f) / (3.0f * k));
    }
    return 1.25f * (0.85f + 0.045f * MinF(MaxF(h - 2.0f, 0.0f), 6.0f)) * (1.0f - 0.35f * MinF(cast, 1.0f));
}

// The cell of a lid's tile (n by n cells) shown at a block's cell (tx, ty): the face word's quarter turns clockwise
// undone, then its flip.
void LidCell(u16 lid, s32 tx, s32 ty, s32 n, s32* pX, s32* pY)
{
    s32 cx = tx, cy = ty;
    for (s32 t = 0; t < ((lid >> 14) & 3); t++)
    {
        const s32 ox = cx;
        cx = cy;
        cy = n - 1 - ox;
    }
    if (lid & block_face::flip)
    {
        cx = n - 1 - cx;
    }
    *pX = cx;
    *pY = cy;
}

// The map from the lids as seen from above (turned and flipped as the face word says), roofs lighter as they rise and
// a shadow to the bottom right of what stands higher (render_map.py's shading).
void BuildMap()
{
    s8 (&sHeight)[kMapBlocks][kMapBlocks] = sHeights;
    static u16 sLid[kMapBlocks][kMapBlocks];
    for (f32& clear : sTileClear)
    {
        clear = -1.0f; // the level's style may differ from the last one's
    }
    for (s32 y = 0; y < kMapBlocks; y++)
    {
        for (s32 x = 0; x < kMapBlocks; x++)
        {
            s32 height = 0;
            u16 lid = 0;
            sHeight[y][x] = TopLid(x, y, &height, &lid) ? static_cast<s8>(height) : -1;
            sLid[y][x] = lid;
            sWater[y][x] = sHeight[y][x] < 0 || gGtx_0x106C->IsWaterTile(lid & block_face::tile_idx_mask);
        }
    }
    // Blocks with no lid at all (a bonus level's unused part of the grid) show as the level's most common water lid.
    std::vector<s32> waterLids(kStyleTiles, 0);
    u16 sea = 0;
    for (s32 y = 0; y < kMapBlocks; y++)
    {
        for (s32 x = 0; x < kMapBlocks; x++)
        {
            const s32 tile = sLid[y][x] & block_face::tile_idx_mask;
            if (sHeight[y][x] >= 0 && sWater[y][x] && ++waterLids[tile] > waterLids[sea & block_face::tile_idx_mask])
            {
                sea = sLid[y][x];
            }
        }
    }
    for (s32 y = 0; y < kMapBlocks && sea; y++)
    {
        for (s32 x = 0; x < kMapBlocks; x++)
        {
            if (sHeight[y][x] < 0)
            {
                sHeight[y][x] = 0;
                sLid[y][x] = sea;
            }
        }
    }
    FindLand(sWater, sLand);
    Picture& map = sPictures[kMapSlot][0];
    map.mWidth = map.mHeight = kMapTexels;
    map.mPixels.assign(static_cast<size_t>(kMapTexels) * kMapTexels, Rgba(0.04f, 0.06f, 0.08f, 1.0f));
    for (s32 y = 0; y < kMapBlocks; y++)
    {
        for (s32 x = 0; x < kMapBlocks; x++)
        {
            if (sHeight[y][x] < 0)
            {
                continue;
            }
            const f32 shade = LidShade(sHeight, x, y);
            const u16 lid = sLid[y][x];
            const s32 tile = lid & block_face::tile_idx_mask;
            for (s32 ty = 0; ty < kTexelsPerBlock; ty++)
            {
                for (s32 tx = 0; tx < kTexelsPerBlock; tx++)
                {
                    s32 cx, cy;
                    LidCell(lid, tx, ty, kTexelsPerBlock, &cx, &cy);
                    const f32* c = sTileCells[tile][cy][cx];
                    map.mPixels[static_cast<size_t>(y * kTexelsPerBlock + ty) * kMapTexels + x * kTexelsPerBlock + tx] =
                        Rgba(c[0] * shade, c[1] * shade, c[2] * shade, 1.0f);
                }
            }
        }
    }
    map.mVersion++;
}

// The gangs' territories, from the map's gang zones.
void FindTurfs()
{
    sTurfs.clear();
    sGangs.clear();
    if (!gGangPool_CA8 || !gMap_0x370->mpZones)
    {
        return;
    }
    for (u16 i = 0; i < gMap_0x370->mpZones->mNumZones; i++)
    {
        const gmp_map_zone* pZone = gMap_0x370->GetZone(i);
        Gang* pGang = pZone && pZone->mZoneType == Gang_14 ? gGangPool_CA8->FindGangByName(pZone->mName) : NULL;
        // As the respect meters (GangPool::FirstGang): the zones of the police and others are no gang of the player's.
        if (pGang && pGang->mUsed && pGang->HasKillRespectChange() && pGang->mArrowColour)
        {
            sTurfs.push_back(Turf{pGang, {static_cast<f32>(pZone->mX), static_cast<f32>(pZone->mY), static_cast<f32>(pZone->mX + pZone->mW),
                                          static_cast<f32>(pZone->mY + pZone->mH)}});
            if (std::find(sGangs.begin(), sGangs.end(), pGang) == sGangs.end())
            {
                sGangs.push_back(pGang);
            }
        }
    }
}

// The districts: the navigation zones by name, each name once at the area-weighted middle of its zones.
// A navigation zone into its district's label, by its name.
void AddDistrict(std::vector<District>* pList, const wchar_t* pName, s32 zx, s32 zy, s32 zw, s32 zh)
{
    const f32 area = static_cast<f32>(zw) * zh;
    const f32 x = zx + zw / 2.0f, y = zy + zh / 2.0f;
    size_t d = 0;
    while (d < pList->size() && wcscmp((*pList)[d].mName, pName))
    {
        d++;
    }
    if (d == pList->size())
    {
        District district = {};
        wcscpy(district.mName, pName);
        pList->push_back(district);
    }
    District& district = (*pList)[d];
    // A running weighted mean: the middle so far, moved toward this zone by its share of the area.
    district.mArea += area;
    district.mX += (x - district.mX) * area / district.mArea;
    district.mY += (y - district.mY) * area / district.mArea;
}

// The largest first: they keep their labels where names crowd.
void SortDistricts(std::vector<District>* pList)
{
    std::sort(pList->begin(), pList->end(), [](const District& a, const District& b) { return a.mArea > b.mArea; });
}

void FindDistricts()
{
    sDistricts.clear();
    if (!gMap_0x370->mpZones || !gText_0x14)
    {
        return;
    }
    for (u16 i = 0; i < gMap_0x370->mpZones->mNumZones; i++)
    {
        gmp_map_zone* pZone = gMap_0x370->GetZone(i);
        wchar_t* pName = pZone && pZone->mZoneType == Navigation_1 && pZone->mW && pZone->mH ? pZone->get_zone_str() : NULL;
        if (!pName)
        {
            continue;
        }
        wchar_t name[48];
        wcsncpy(name, gText_0x14->StrToUpper(pName), 47);
        name[47] = 0;
        AddDistrict(&sDistricts, name, pZone->mX, pZone->mY, pZone->mW, pZone->mH);
    }
    SortDistricts(&sDistricts);
}

// A pin, unless one of its kind is already within this many blocks: one for a garage's bays, a station's platforms.
void AddPin(f32 x, f32 y, Slot slot, f32 apart)
{
    for (const Pin& pin : sPins)
    {
        if (pin.mSlot == slot && fabsf(pin.mX - x) < apart && fabsf(pin.mY - y) < apart)
        {
            return;
        }
    }
    sPins.push_back(Pin{x, y, slot});
}

// The church: an area where the player on foot starts a thread whose first commands save the game (THREAD_DECLARE5,
// then DO_SAVE_GAME, as tools/fullmap.py reads the .scr). The trigger's position is the area's centre (its touch point).
void FindChurches()
{
    if (!gScriptManager)
    {
        return;
    }
    const u16 kNumBasePointers = GTA2_COUNTOF(gScriptManager->mBasePointers);
    for (u16 i = 0; i < kNumBasePointers; i++)
    {
        const SCR_CMD_HEADER* pCmd = gScriptManager->GetBasePointer(i);
        if (!pCmd || pCmd->mType != SCRCMD_THREAD_DECLARE5)
        {
            continue;
        }
        const SCR_CHAR_AREA_ANY* pArea = reinterpret_cast<const SCR_CHAR_AREA_ANY*>(pCmd);
        s32 next = pArea->mThreadStartCmd;
        bool saves = false;
        for (s32 k = 0; k < 4 && next > 0 && next < kNumBasePointers && !saves; k++)
        {
            const SCR_CMD_HEADER* pThreadCmd = gScriptManager->GetBasePointer(static_cast<u16>(next));
            if (!pThreadCmd)
            {
                break;
            }
            saves = pThreadCmd->mType == SCRCMD_DO_SAVE_GAME;
            next = pThreadCmd->mCmdNext;
        }
        if (saves)
        {
            sPins.push_back(Pin{ToF(pArea->mX), ToF(pArea->mY), kSaveSlot});
        }
    }
}

// A garage's pin by what its bays sell (Car::HandleShops): a car weapon by its type, plates, else a respray in that
// colour.
Slot GarageSlot(u8 type)
{
    switch (type)
    {
        case car_shop_type::car_smg_250:
            return kGunShopSlot;
        case car_shop_type::oil_stain_251:
            return kOilShopSlot;
        case car_shop_type::mines_252:
            return kMineShopSlot;
        case car_shop_type::car_bomb_254:
            return kBombShopSlot;
        case car_shop_type::change_plates_253:
            return kGarageSlot;
        default:
            return kResprayShopSlot;
    }
}

// The garages: car shop bays (car_shop_130 objects), each respraying or selling a car weapon (Car::HandleShops), in a
// row two blocks apart: one pin for the row. Those the level's script declares (OBJ_DATA, opcodes 15 to 20, as
// tools/fullmap.py reads them), wherever the player is, and those in the object pool, which a job's script may add.
void FindGarages()
{
    const f32 kRow = 12.0f;
    if (gScriptManager)
    {
        const u16 kNumBasePointers = GTA2_COUNTOF(gScriptManager->mBasePointers);
        for (u16 i = 0; i < kNumBasePointers; i++)
        {
            const SCR_CMD_HEADER* pCmd = gScriptManager->GetBasePointer(i);
            if (!pCmd || pCmd->mType < SCRCMD_OBJ_DECSET_2D || pCmd->mType > SCRCMD_OBJ_DECSET_3D_STR)
            {
                continue;
            }
            const SCR_OBJ_DATA* pObj = reinterpret_cast<const SCR_OBJ_DATA*>(pCmd);
            if (pObj->mObjId == objects::car_shop_130)
            {
                AddPin(ToF(pObj->mPos.x), ToF(pObj->mPos.y), GarageSlot(pObj->mValueShopType), kRow);
            }
        }
    }
    for (Object* pObj = gObject_2C_Pool ? gObject_2C_Pool->GetFirstUsed() : NULL; pObj; pObj = pObj->mpNext)
    {
        if (pObj->mModel == objects::car_shop_130 && pObj->mSprite)
        {
            AddPin(ToF(pObj->mSprite->mXy.x), ToF(pObj->mSprite->mXy.y), GarageSlot(pObj->GetPedRefIdx()), kRow);
        }
    }
}

// The cranes the level's script set up (CranePool), at their rotors.
void FindCranes()
{
    if (!gCranePool_D9C)
    {
        return;
    }
    for (s32 i = 0; i < gCranePool_D9C->mCount && i < GTA2_COUNTOF_S(gCranePool_D9C->mCranes); i++)
    {
        const Crane& crane = gCranePool_D9C->mCranes[i];
        if (crane.mRotorObj && crane.mRotorObj->mSprite)
        {
            AddPin(ToF(crane.mRotorObj->mSprite->mXy.x), ToF(crane.mRotorObj->mSprite->mXy.y), kCraneSlot, 4.0f);
        }
    }
}

// The train stations: their platforms' zones.
void FindStations()
{
    if (!gMap_0x370->mpZones)
    {
        return;
    }
    for (u16 i = 0; i < gMap_0x370->mpZones->mNumZones; i++)
    {
        const gmp_map_zone* pZone = gMap_0x370->GetZone(i);
        if (pZone && pZone->mZoneType == gmp_zone_type_enum::railway_station_platform)
        {
            AddPin(pZone->mX + pZone->mW / 2.0f, pZone->mY + pZone->mH / 2.0f, kStationSlot, 8.0f);
        }
    }
}

// Each gang's colour, the brighter half of its respect meter pip's texels (user sprite 70 plus its arrow colour, as
// tools/fullmap.py takes it): its bar's colour beside its icon on the HUD, read from the player's style once per level.
const s32 kMaxArrowColours = 16;
const f32 kMinValue = 0.85f;
f32 sGangColours[kMaxArrowColours][3];
bool sGangColourRead[kMaxArrowColours];

void ReadGangColour(s32 arrowColour)
{
    sGangColours[arrowColour][0] = -1;
    if (70 + arrowColour >= gGtx_0x106C->GetSpriteBaseOfType(sprite_types_enum::user_6))
    {
        return;
    }
    const u16 index = gGtx_0x106C->GetSpriteTrueIndex(sprite_types_enum::user_6, static_cast<s16>(70 + arrowColour));
    const sprite_index* pSprite = gGtx_0x106C->get_sprite_index(index);
    if (!pSprite || !pSprite->mpData)
    {
        return;
    }
    const s16 palette = gGtx_0x106C->GetTruePalette(palette_types_enum::sprites_2, static_cast<s16>(index));
    const u8* pPalette = gGtx_0x106C->GetPalData(gGtx_0x106C->get_phys_pal(palette));
    struct Texel
    {
        f32 mBrightness;
        f32 mRgb[3];
    };
    std::vector<Texel> texels;
    for (s32 y = 0; y < pSprite->mHeight; y++)
    {
        for (s32 x = 0; x < pSprite->mWidth; x++)
        {
            const u8 c = pSprite->mpData[y * 256 + x];
            if (c)
            {
                const u8* pColour = pPalette + c * 256;
                texels.push_back(Texel{static_cast<f32>(pColour[0] + pColour[1] + pColour[2]),
                                       {pColour[2] / 255.0f, pColour[1] / 255.0f, pColour[0] / 255.0f}});
            }
        }
    }
    if (texels.empty())
    {
        return;
    }
    std::vector<f32> sorted;
    for (const Texel& t : texels)
    {
        sorted.push_back(t.mBrightness);
    }
    std::sort(sorted.begin(), sorted.end());
    const f32 median = sorted[sorted.size() / 2];
    f32 sum[3] = {0, 0, 0};
    s32 count = 0;
    for (const Texel& t : texels)
    {
        if (t.mBrightness >= median)
        {
            for (s32 k = 0; k < 3; k++)
            {
                sum[k] += t.mRgb[k];
            }
            count++;
        }
    }
    // Its hue and saturation at a value of at least kMinValue.
    f32* rgb = sGangColours[arrowColour];
    for (s32 k = 0; k < 3; k++)
    {
        rgb[k] = sum[k] / count;
    }
    const f32 high = MaxF(rgb[0], MaxF(rgb[1], rgb[2]));
    if (high > 0.0f)
    {
        const f32 value = MaxF(high, kMinValue);
        for (s32 k = 0; k < 3; k++)
        {
            rgb[k] *= value / high;
        }
    }
}
} // namespace

Picture sPictures[kNumSlots][2];
bool sWater[kMapBlocks][kMapBlocks];
s8 sHeights[kMapBlocks][kMapBlocks];
std::vector<Pin> sPins;
std::vector<Turf> sTurfs;
std::vector<Gang*> sGangs;
std::vector<District> sDistricts;
bool sWaypoint;
f32 sWaypointX, sWaypointY;

bool Load()
{
    if (sLoaded)
    {
        return sLoadedOk;
    }
    sLoaded = true;
    sLoadedOk = true;
    for (const Art& art : kArt)
    {
        for (s32 s = 0; s < 2; s++)
        {
            Picture& p = sPictures[art.mSlot][s];
            sLoadedOk &= PortPng::Decode(art.mPng[s], art.mSize[s], &p.mPixels, &p.mWidth, &p.mHeight);
        }
    }
    // The blip grey: the red dome's shading, its brightest texel white, to take the targets' colour.
    for (s32 s = 0; s < 2 && sLoadedOk; s++)
    {
        Picture& grey = sPictures[kGreyBlipSlot][s];
        u32 brightest = 1;
        for (u32 c : grey.mPixels)
        {
            brightest = (c & 0xFF) > brightest ? (c & 0xFF) : brightest;
        }
        for (u32& c : grey.mPixels)
        {
            const u32 v = (c & 0xFF) * 255 / brightest;
            c = (c & 0xFF000000u) | v | (v << 8) | (v << 16);
        }
    }
    return sLoadedOk;
}

bool GangColour(s32 arrowColour, f32* pRgb)
{
    if (arrowColour <= 0 || arrowColour >= kMaxArrowColours)
    {
        return false;
    }
    if (!sGangColourRead[arrowColour])
    {
        sGangColourRead[arrowColour] = true;
        ReadGangColour(arrowColour);
    }
    if (sGangColours[arrowColour][0] < 0)
    {
        return false;
    }
    memcpy(pRgb, sGangColours[arrowColour], sizeof(sGangColours[arrowColour]));
    return true;
}

bool WaypointAt(f32 x, f32 y)
{
    return sWaypoint && fabsf(sWaypointX - x) < 0.5f && fabsf(sWaypointY - y) < 0.5f;
}

bool ToggleJobWaypoint(f32 x, f32 y)
{
    ToggleWaypoint(x, y, 0.5f);
    return sWaypoint;
}

void ToggleWaypoint(f32 x, f32 y, f32 radius)
{
    if (sWaypoint && fabsf(sWaypointX - x) < radius && fabsf(sWaypointY - y) < radius)
    {
        sWaypoint = false;
        return;
    }
    sWaypoint = true;
    sWaypointX = MinF(MaxF(x, 0.0f), static_cast<f32>(kMapBlocks));
    sWaypointY = MinF(MaxF(y, 0.0f), static_cast<f32>(kMapBlocks));
}

// What the styled map was last made from (BuildStyled): the gangs' territories and colours, and the map's version.
static std::vector<f32> sStyledFrom;
static u32 sStyledMapVersion;
static bool sStyledMade;

// The map's own colours, each gang's territory tinted with the gang's colour and edged with it, as San Andreas shows
// the territories of its gang wars. Made again only when the territories or their colours changed: the MAP opens with
// every pause, and the million texels and their upload took a moment on the Vita.
void BuildStyled()
{
    static s8 sTurf[kMapBlocks][kMapBlocks]; // index in sGangs and colours, -1 none
    std::vector<std::array<f32, 4>> colours; // r, g, b and how pale, by sGangs
    for (const Gang* pGang : sGangs)
    {
        std::array<f32, 4> rgb = {-1, -1, -1, 0};
        if (GangColour(pGang->mArrowColour, rgb.data()))
        {
            // How pale it is, from 0 for a strong colour to 1 for grey: a pale one lightens its territory.
            const f32 high = MaxF(rgb[0], MaxF(rgb[1], rgb[2])), low = MinF(rgb[0], MinF(rgb[1], rgb[2]));
            rgb[3] = MinF(MaxF((0.6f - (high - low) / high) / 0.3f, 0.0f), 1.0f);
        }
        colours.push_back(rgb);
    }
    std::vector<f32> from;
    for (const Turf& turf : sTurfs)
    {
        from.push_back(static_cast<f32>(std::find(sGangs.begin(), sGangs.end(), turf.mGang) - sGangs.begin()));
        from.insert(from.end(), turf.mRect, turf.mRect + 4);
    }
    for (const std::array<f32, 4>& rgb : colours)
    {
        from.insert(from.end(), rgb.begin(), rgb.end());
    }
    const Picture& map = sPictures[kMapSlot][0];
    Picture& styled = sPictures[kStyledSlot][0];
    if (sStyledMade && from == sStyledFrom && map.mVersion == sStyledMapVersion && !styled.mPixels.empty())
    {
        return;
    }
    sStyledMade = true;
    sStyledFrom.swap(from);
    sStyledMapVersion = map.mVersion;

    memset(sTurf, -1, sizeof(sTurf));
    for (const Turf& turf : sTurfs)
    {
        const size_t g = std::find(sGangs.begin(), sGangs.end(), turf.mGang) - sGangs.begin();
        for (s32 y = static_cast<s32>(turf.mRect[1]); y < static_cast<s32>(turf.mRect[3]) && y < kMapBlocks; y++)
        {
            for (s32 x = static_cast<s32>(turf.mRect[0]); x < static_cast<s32>(turf.mRect[2]) && x < kMapBlocks; x++)
            {
                sTurf[y][x] = static_cast<s8>(g);
            }
        }
    }
    const auto turfAt = [](s32 x, s32 y) { return x < 0 || y < 0 || x >= kMapBlocks || y >= kMapBlocks ? -1 : sTurf[y][x]; };
    styled.mPixels = map.mPixels;
    styled.mWidth = styled.mHeight = kMapTexels;
    styled.mVersion++;
    // By block: the blocks of no territory (most of a city) left as the map has them.
    for (s32 by = 0; by < kMapBlocks; by++)
    {
        for (s32 bx = 0; bx < kMapBlocks; bx++)
        {
            const s32 g = sTurf[by][bx];
            if (g < 0 || sWater[by][bx] || colours[static_cast<size_t>(g)][0] < 0)
            {
                continue;
            }
            const f32* tint = colours[static_cast<size_t>(g)].data();
            // The territory's edge: the outer texels of a block next to another territory or none.
            const bool edgeLeft = turfAt(bx - 1, by) != g, edgeRight = turfAt(bx + 1, by) != g;
            const bool edgeTop = turfAt(bx, by - 1) != g, edgeBottom = turfAt(bx, by + 1) != g;
            for (s32 sy = 0; sy < kTexelsPerBlock; sy++)
            {
                u32* row = &styled.mPixels[static_cast<size_t>(by * kTexelsPerBlock + sy) * kMapTexels + bx * kTexelsPerBlock];
                for (s32 sx = 0; sx < kTexelsPerBlock; sx++)
                {
                    const bool edge = (sx == 0 && edgeLeft) || (sx == kTexelsPerBlock - 1 && edgeRight) || (sy == 0 && edgeTop) ||
                        (sy == kTexelsPerBlock - 1 && edgeBottom);
                    u32& c = row[sx];
                    const f32 rgb[3] = {(c & 0xFF) / 255.0f, ((c >> 8) & 0xFF) / 255.0f, ((c >> 16) & 0xFF) / 255.0f};
                    const f32 lum = 0.30f * rgb[0] + 0.59f * rgb[1] + 0.11f * rgb[2];
                    const f32 k = edge ? 0.85f : 0.4f;
                    f32 out[3];
                    for (s32 i = 0; i < 3; i++)
                    {
                        // The tint keeps the map's light and shade: the gang's colour at the texel's brightness, lighter if pale.
                        const f32 tinted = tint[i] * (0.3f + 1.1f * lum + (0.5f - 0.6f * lum) * tint[3]);
                        out[i] = rgb[i] + (tinted - rgb[i]) * k;
                    }
                    c = Rgba(out[0], out[1], out[2], 1.0f);
                }
            }
        }
    }
}

bool PrepareStyled()
{
    if (sStyledMade || sTurfs.empty())
    {
        return false;
    }
    const Uint64 start = SDL_GetTicksNS();
    BuildStyled();
    SDL_Log("Minimap: the MAP's picture tinted with %d gangs' territories in %.1f ms", static_cast<int>(sGangs.size()),
            (SDL_GetTicksNS() - start) / 1e6);
    return true;
}

void LandBounds(f32* pRect)
{
    memcpy(pRect, sLand, sizeof(sLand));
}

// Another main district's map for CARS' car page, read from its files as the game reads them (Map_0x370::load_dmap,
// load_zone; gtx_0x106C::LoadChunk), at kOtherTexels a block: kept until another's.
std::vector<District> sOtherDistricts;
f32 sOtherLand[4];
static char sOtherGmp[64];

namespace
{
const s32 kOtherTexels = 2;

bool ReadWhole(const char* pPath, std::vector<u8>* pOut)
{
    FILE* pFile = fopen(pPath, "rb");
    if (!pFile)
    {
        return false;
    }
    bool ok = !fseek(pFile, 0, SEEK_END);
    const long size = ok ? ftell(pFile) : -1;
    ok = size > 0 && !fseek(pFile, 0, SEEK_SET);
    if (ok)
    {
        pOut->resize(static_cast<size_t>(size));
        ok = fread(&(*pOut)[0], 1, pOut->size(), pFile) == pOut->size();
    }
    fclose(pFile);
    return ok;
}

// A style's chunks a map's picture needs: the tiles' palette base (PALB's first word), the virtual palettes (PALX), the
// physical ones (PPAL), the tiles (TILE) and the water tiles (SPEC's third list).
struct StyleTiles
{
    u16 mBase;
    std::vector<u16> mPalx;
    std::vector<u8> mPpal, mTiles;
    std::vector<bool> mWater;
};

bool ReadStyleTiles(const char* pPath, StyleTiles* pOut)
{
    FILE* pFile = fopen(pPath, "rb");
    if (!pFile)
    {
        return false;
    }
    pOut->mBase = 0;
    pOut->mWater.assign(1024, false);
    u8 header[6];
    bool ok = fread(header, 1, sizeof(header), pFile) == sizeof(header) && !memcmp(header, "GBST", 4);
    u8 chunk[8];
    while (ok && fread(chunk, 1, sizeof(chunk), pFile) == sizeof(chunk))
    {
        u32 size;
        memcpy(&size, chunk + 4, sizeof(size));
        std::vector<u8> data;
        const bool wanted = !memcmp(chunk, "PALB", 4) || !memcmp(chunk, "PALX", 4) || !memcmp(chunk, "PPAL", 4) ||
            !memcmp(chunk, "TILE", 4) || !memcmp(chunk, "SPEC", 4);
        if (!wanted)
        {
            ok = !fseek(pFile, static_cast<long>(size), SEEK_CUR);
            continue;
        }
        data.resize(size);
        ok = size < (16u << 20) && (!size || fread(&data[0], 1, size, pFile) == size);
        if (!ok)
        {
            break;
        }
        if (!memcmp(chunk, "PALB", 4) && size >= 2)
        {
            memcpy(&pOut->mBase, &data[0], 2);
        }
        else if (!memcmp(chunk, "PALX", 4))
        {
            pOut->mPalx.resize(size / 2);
            memcpy(pOut->mPalx.data(), data.data(), pOut->mPalx.size() * 2);
        }
        else if (!memcmp(chunk, "PPAL", 4))
        {
            pOut->mPpal.swap(data);
        }
        else if (!memcmp(chunk, "TILE", 4))
        {
            pOut->mTiles.swap(data);
        }
        else
        {
            // Lists of tiles, each ended by 0 (gtx_0x106C::load_spec): the third is water.
            s32 list = 0;
            for (size_t p = 0; p + 2 <= data.size() && list < 3; p += 2)
            {
                u16 tile;
                memcpy(&tile, &data[p], 2);
                if (!tile)
                {
                    list++;
                }
                else if (list == 2 && tile < 1024)
                {
                    pOut->mWater[tile] = true;
                }
            }
        }
    }
    fclose(pFile);
    return !pOut->mPalx.empty() && !pOut->mPpal.empty() && !pOut->mTiles.empty();
}
} // namespace

s32 LoadOtherMap(const char* pGmp, const char* pSty, MapZone* pZones, s32 max)
{
    std::vector<u8> gmp;
    if (!ReadWhole(pGmp, &gmp) || gmp.size() < 6 || memcmp(&gmp[0], "GBMP", 4))
    {
        return -1;
    }
    // The blocks: per column (256x256) its column word's index; a column: its height, its first level, then a block per
    // level from there; a block: its faces, the lid the fifth word.
    const u8* pBase = NULL;
    const u8* pColumns = NULL;
    const u8* pBlocks = NULL;
    u32 columnWords = 0, numBlocks = 0;
    s32 zones = 0;
    for (size_t p = 6; p + 8 <= gmp.size();)
    {
        u32 size;
        memcpy(&size, &gmp[p + 4], 4);
        const size_t at = p + 8;
        if (size > gmp.size() - at)
        {
            break;
        }
        if (!memcmp(&gmp[p], "DMAP", 4) && size >= 0x40008)
        {
            memcpy(&columnWords, &gmp[at + 0x40000], 4);
            if (columnWords <= (size - 0x40008) / 4)
            {
                memcpy(&numBlocks, &gmp[at + 0x40004 + columnWords * 4], 4);
                if (numBlocks <= (size - 0x40008 - columnWords * 4) / 12)
                {
                    pBase = &gmp[at];
                    pColumns = &gmp[at + 0x40004];
                    pBlocks = &gmp[at + 0x40008 + columnWords * 4];
                }
            }
        }
        else if (!memcmp(&gmp[p], "ZONE", 4))
        {
            for (size_t z = at; z + 6 <= at + size && zones < max;)
            {
                MapZone& zone = pZones[zones++];
                const u8* q = &gmp[z];
                zone.mType = q[0];
                zone.mX = q[1];
                zone.mY = q[2];
                zone.mW = q[3];
                zone.mH = q[4];
                const size_t length = q[5] < sizeof(zone.mName) - 1 ? q[5] : sizeof(zone.mName) - 1;
                memset(zone.mName, 0, sizeof(zone.mName));
                memcpy(zone.mName, q + 6, z + 6 + length <= at + size ? length : 0);
                z += 6 + q[5];
            }
        }
        p = at + size;
    }
    if (!pBase)
    {
        return -1;
    }
    if (!strcmp(sOtherGmp, pGmp))
    {
        return zones;
    }
    StyleTiles style;
    if (!ReadStyleTiles(pSty, &style))
    {
        return -1;
    }
    const Uint64 start = SDL_GetTicksNS();
    // Per tile, worked out once it is a top lid: its see-through share and its colour in kOtherTexels cells.
    std::vector<f32> clear(kStyleTiles, -1.0f);
    std::vector<f32> cells(static_cast<size_t>(kStyleTiles) * kOtherTexels * kOtherTexels * 3, 0.0f);
    const auto readTile = [&](s32 tile) {
        if (clear[tile] >= 0.0f)
        {
            return;
        }
        clear[tile] = 1.0f;
        const size_t texelsAt = static_cast<size_t>(((tile & ~3) * 64 + (tile & 3)) * 64);
        const size_t virtualPalette = static_cast<size_t>(style.mBase) + tile;
        if (texelsAt + 63 * 256 + 64 > style.mTiles.size() || virtualPalette >= style.mPalx.size())
        {
            return;
        }
        const u32 phys = style.mPalx[virtualPalette];
        const size_t paletteAt = 4 * ((phys & 63) + ((phys & 0xFFFFC0u) << 8));
        if (paletteAt + 255 * 256 + 4 > style.mPpal.size())
        {
            return;
        }
        const u8* pTexels = &style.mTiles[texelsAt];
        const u8* pPalette = &style.mPpal[paletteAt];
        const s32 cell = 64 / kOtherTexels;
        s32 see = 0;
        for (s32 cy = 0; cy < kOtherTexels; cy++)
        {
            for (s32 cx = 0; cx < kOtherTexels; cx++)
            {
                u32 sum[3] = {0, 0, 0};
                s32 n = 0;
                for (s32 y = cy * cell; y < (cy + 1) * cell; y++)
                {
                    for (s32 x = cx * cell; x < (cx + 1) * cell; x++)
                    {
                        const u8 index = pTexels[y * 256 + x];
                        if (!index)
                        {
                            see++;
                            continue;
                        }
                        const u8* pColour = pPalette + index * 256;
                        sum[0] += pColour[2];
                        sum[1] += pColour[1];
                        sum[2] += pColour[0];
                        n++;
                    }
                }
                f32* c = &cells[((static_cast<size_t>(tile) * kOtherTexels + cy) * kOtherTexels + cx) * 3];
                for (s32 k = 0; k < 3; k++)
                {
                    c[k] = n ? sum[k] / (n * 255.0f) : 0.0f;
                }
            }
        }
        clear[tile] = see / 4096.0f;
    };
    // Each column's top lid, as TopLid finds it.
    static s8 sHeight[kMapBlocks][kMapBlocks];
    static u16 sLid[kMapBlocks][kMapBlocks];
    static bool sOtherWater[kMapBlocks][kMapBlocks];
    for (s32 y = 0; y < kMapBlocks; y++)
    {
        for (s32 x = 0; x < kMapBlocks; x++)
        {
            sHeight[y][x] = -1;
            sLid[y][x] = 0;
            u32 column;
            memcpy(&column, pBase + (static_cast<size_t>(y) * kMapBlocks + x) * 4, 4);
            if (column + 1 > columnWords)
            {
                sOtherWater[y][x] = true;
                continue;
            }
            const u8* pColumn = pColumns + static_cast<size_t>(column) * 4;
            const s32 height = pColumn[0] < kLevels ? pColumn[0] : kLevels, offset = pColumn[1];
            for (s32 z = height - 1; z >= offset; z--)
            {
                u32 block;
                if (column + 1 + (z - offset) >= columnWords)
                {
                    continue;
                }
                memcpy(&block, pColumn + 4 + (z - offset) * 4, 4);
                if (block >= numBlocks)
                {
                    continue;
                }
                u16 lid;
                memcpy(&lid, pBlocks + static_cast<size_t>(block) * 12 + 8, 2);
                const s32 tile = lid & block_face::tile_idx_mask;
                if (!tile || tile >= kStyleTiles)
                {
                    continue;
                }
                readTile(tile);
                if (z > 0 && clear[tile] > 0.6f)
                {
                    continue;
                }
                sHeight[y][x] = static_cast<s8>(z);
                sLid[y][x] = lid;
                break;
            }
            sOtherWater[y][x] = sHeight[y][x] < 0 || style.mWater[sLid[y][x] & block_face::tile_idx_mask];
        }
    }
    // No lid: the most common water lid, as BuildMap.
    std::vector<s32> waterLids(kStyleTiles, 0);
    u16 sea = 0;
    for (s32 y = 0; y < kMapBlocks; y++)
    {
        for (s32 x = 0; x < kMapBlocks; x++)
        {
            const s32 tile = sLid[y][x] & block_face::tile_idx_mask;
            if (sHeight[y][x] >= 0 && sOtherWater[y][x] && ++waterLids[tile] > waterLids[sea & block_face::tile_idx_mask])
            {
                sea = sLid[y][x];
            }
        }
    }
    for (s32 y = 0; y < kMapBlocks && sea; y++)
    {
        for (s32 x = 0; x < kMapBlocks; x++)
        {
            if (sHeight[y][x] < 0)
            {
                sHeight[y][x] = 0;
                sLid[y][x] = sea;
            }
        }
    }
    FindLand(sOtherWater, sOtherLand);
    Picture& map = sPictures[kMapSlot][1];
    map.mWidth = map.mHeight = kMapBlocks * kOtherTexels;
    map.mPixels.assign(static_cast<size_t>(map.mWidth) * map.mHeight, Rgba(0.04f, 0.06f, 0.08f, 1.0f));
    for (s32 y = 0; y < kMapBlocks; y++)
    {
        for (s32 x = 0; x < kMapBlocks; x++)
        {
            if (sHeight[y][x] < 0)
            {
                continue;
            }
            const f32 shade = LidShade(sHeight, x, y);
            const u16 lid = sLid[y][x];
            const s32 tile = lid & block_face::tile_idx_mask;
            for (s32 ty = 0; ty < kOtherTexels; ty++)
            {
                for (s32 tx = 0; tx < kOtherTexels; tx++)
                {
                    s32 cx, cy;
                    LidCell(lid, tx, ty, kOtherTexels, &cx, &cy);
                    const f32* c = &cells[((static_cast<size_t>(tile) * kOtherTexels + cy) * kOtherTexels + cx) * 3];
                    map.mPixels[static_cast<size_t>(y * kOtherTexels + ty) * map.mWidth + x * kOtherTexels + tx] =
                        Rgba(c[0] * shade, c[1] * shade, c[2] * shade, 1.0f);
                }
            }
        }
    }
    map.mVersion++;
    // Its districts' names, from its navigation zones of three letters as gmp_map_zone::get_zone_str finds them.
    sOtherDistricts.clear();
    for (s32 i = 0; i < zones && gText_0x14; i++)
    {
        const MapZone& zone = pZones[i];
        if (zone.mType != Navigation_1 || !zone.mW || !zone.mH || strlen(zone.mName) != 3 || !gText_0x14->KeyExists(zone.mName))
        {
            continue;
        }
        wchar_t name[48];
        wcsncpy(name, gText_0x14->StrToUpper(gText_0x14->Find(zone.mName)), 47);
        name[47] = 0;
        AddDistrict(&sOtherDistricts, name, zone.mX, zone.mY, zone.mW, zone.mH);
    }
    SortDistricts(&sOtherDistricts);
    snprintf(sOtherGmp, sizeof(sOtherGmp), "%s", pGmp);
    SDL_Log("Minimap: %s's map for CARS in %.1f ms", pGmp, (SDL_GetTicksNS() - start) / 1e6);
    return zones;
}

bool Found(const Pin& pin)
{
    // The church is where the player saves, so it is always shown.
    return pin.mSlot == kSaveSlot || PortExplored::IsExplored(pin.mX, pin.mY);
}

const Sprite* PlayerSprite()
{
    const Player* pPlayer = gGame_0x40 ? gGame_0x40->mLocalPlayer : NULL;
    Ped* pPed = pPlayer ? pPlayer->mPlayerPed : NULL;
    // A drowned player has neither a car nor a body until the restart
    return pPed && (pPed->mCar || pPed->mGameObject) ? pPed->GetSprite() : NULL;
}

const Sprite* ReadySprite()
{
    return sBuilt ? PlayerSprite() : NULL;
}

void Step()
{
    const Sprite* pSprite = ReadySprite();
    if (!pSprite)
    {
        return;
    }
    const f32 toWaypointX = ToF(pSprite->mXy.x) - sWaypointX, toWaypointY = ToF(pSprite->mXy.y) - sWaypointY;
    if (sWaypoint && fabsf(toWaypointX) < kWaypointReached && fabsf(toWaypointY) < kWaypointReached)
    {
        sWaypoint = false;
    }
    if (--sPinCountdown <= 0)
    {
        sPinCountdown = kPinRefreshSteps;
        sPins.clear();
        FindTurfs();
        FindStations();
        FindGarages();
        FindCranes();
        FindChurches(); // last, drawn over the others
    }
}
#endif

void Reset()
{
#if defined(GTA2_PORT_SDL)
    // A new level: nothing of the last one's is kept, its gangs' pointers least of all.
    sBuilt = false;
    sPinCountdown = 0;
    sPins.clear();
    sTurfs.clear();
    sGangs.clear();
    sDistricts.clear();
    sWaypoint = false;
    memset(sGangColourRead, 0, sizeof(sGangColourRead));
    sStyledMade = false;
    ResetCityMap();
    // Built while the level loads, not on the first frame that shows it; the MAP and the minimap are off in a network game.
    if (!IsNetworkGame() && gGtx_0x106C && gMap_0x370 && gMap_0x370->mpDmap && gMap_0x370->mpDmap->mBlock && Load())
    {
        BuildMap();
        ReadyScreen();
        FindDistricts();
        sBuilt = true;
    }
#endif
}
} // namespace PortMinimap

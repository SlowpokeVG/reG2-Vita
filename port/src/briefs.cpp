#include "briefs.hpp"
#include "Globals.hpp"
#include "Hud.hpp"
#include "TextTable.hpp"
#include "saves.hpp"
#include <string.h>

namespace PortBriefs
{
namespace
{
void Add(const Hud_BriefEntry* pBrief, std::vector<u8>* pOut)
{
    const char_type* pKey = pBrief->mBriefIdStr;
    pOut->insert(pOut->end(), pKey, pKey + strlen(pKey) + 1);
    const u8* pCost = reinterpret_cast<const u8*>(&pBrief->mCostParam);
    pOut->insert(pOut->end(), pCost, pCost + sizeof(pBrief->mCostParam));
}
} // namespace

void Save(std::vector<u8>* pOut)
{
    pOut->clear();
    if (!gHud_2B00)
    {
        return;
    }
    // Those still to come are the newest, the one shown is behind them
    const Hud_Brief& brief = gHud_2B00->mBrief;
    std::vector<const Hud_BriefEntry*> list;
    for (const Hud_BriefEntry* pBrief = brief.mCurrBriefs; pBrief; pBrief = pBrief->mpNext)
    {
        list.insert(list.begin(), pBrief);
    }
    for (const Hud_BriefEntry* pBrief = brief.mPrevBriefs; pBrief; pBrief = pBrief->mpNext)
    {
        list.push_back(pBrief);
    }
    for (size_t i = 0; i < list.size(); i++)
    {
        const bool again = i && !strcmp(list[i]->mBriefIdStr, list[i - 1]->mBriefIdStr) && list[i]->mCostParam == list[i - 1]->mCostParam;
        if (!again)
        {
            Add(list[i], pOut);
        }
    }
}

void Start(const char_type* pSaveName)
{
    std::vector<u8> briefs;
    if (!gHud_2B00 || !gText_0x14 || !PortSaves::ReadBriefs(pSaveName, &briefs))
    {
        return;
    }
    Hud_Brief& brief = gHud_2B00->mBrief;
    Hud_BriefEntry** ppLast = &brief.mPrevBriefs;
    while (*ppLast)
    {
        ppLast = &(*ppLast)->mpNext;
    }
    for (size_t at = 0; at < briefs.size() && brief.mFreeBriefs;)
    {
        const char_type* pKey = reinterpret_cast<const char_type*>(&briefs[at]);
        const void* pEnd = memchr(pKey, 0, briefs.size() - at);
        const size_t size = pEnd ? static_cast<const char_type*>(pEnd) - pKey + 1 : 0;
        s32 cost;
        if (!size || briefs.size() - at - size < sizeof(cost))
        {
            return;
        }
        memcpy(&cost, &briefs[at + size], sizeof(cost));
        at += size + sizeof(cost);
        // A text that is no more
        if (strlen(pKey) >= sizeof(brief.mFreeBriefs->mBriefIdStr) || !gText_0x14->KeyExists(pKey))
        {
            continue;
        }
        Hud_BriefEntry* pBrief = brief.mFreeBriefs;
        brief.mFreeBriefs = pBrief->mpNext;
        strcpy(pBrief->mBriefIdStr, pKey);
        pBrief->mBriefPriority = 0;
        pBrief->mWasDisplayed = 1;
        pBrief->mCostParam = cost;
        pBrief->mpNext = NULL;
        *ppLast = pBrief;
        ppLast = &pBrief->mpNext;
    }
}
} // namespace PortBriefs

// The briefs already shown, which the pause menu's MESSAGES and the brief's key show again, kept in a save.
#pragma once

#include "types.hpp"
#include <vector>

namespace PortBriefs
{
// Those of the level, the newest first: for each its text's key with its end, then its cost, an s32.
void Save(std::vector<u8>* pOut);
// A level starts, its texts loaded: those of its save, none without one.
void Start(const char_type* pSaveName);
} // namespace PortBriefs

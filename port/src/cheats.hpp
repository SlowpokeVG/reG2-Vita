// CHEATS (settings.hpp) for the player of a single player game, at once and for as long as they are on: GOD MODE and ALL
// WEAPONS as the game's own cheats do (RSJABBER's do_invulnerable, GODOFGTA's weapons), and the original's other cheat codes
// (Frontend::HandleCheatCode) through their flags, besides any code typed as the player's name. Not in a network game or a
// replay.
#pragma once

#include "types.hpp"

namespace PortCheats
{
// As a single player game starts, before its level: the codes' flags kept, the settings' plain ones set.
void BeforeGame();
// After each logic step.
void AfterStep();
// What a save keeps of a weapon with <clips>: without ENDLESS AMMO, which a save would turn into 255 of them.
u8 ClipsToSave(s32 weapon, u8 clips);
// As a game ends: the codes' flags as they were.
void Reset();
} // namespace PortCheats

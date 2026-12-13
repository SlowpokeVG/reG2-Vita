// The gamepads, all of them at once: a button counts if held on any, the sticks and triggers are the ones
// of the pad that gave the last input. The game never sees them as devices: in game, each control's pad binding (pad_<n> in
// the registry's Control key, next to the keyboard's <n>) presses that control's keyboard key, so
// both work at once with the game's keyboard code; Start opens the pause menu (Escape), which the
// d-pad, A and B drive (X too on its MAP), as they answer the quit message. In the frontend it drives the menus as the
// arrows, Enter and Escape. With TWIN STICK on foot, the sticks move and aim (port_TwinStickInput) and RT
// attacks. Each control's second key (alt_<n>), a key, mouse button or wheel notch, presses it the same way.
// A network game's round: Back held shows the scoreboard (ready and votes are in the Start menu), and the results' map
// list takes the d-pad and A. SCORES, a 13th binding the game never sees, holds the scoreboard too. PREVIOUS STATION and
// NEXT STATION, outside a network game, press their key as the game's controls do: the pause menu takes it. The Vita's
// GAS and BRAKE, pad inputs alone, are a vehicle's pedals: theirs in a vehicle, whatever other control has them too.
#define DIRECTINPUT_VERSION 0x0700
#include <windows.h>
#include <dinput.h>
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port_platform.hpp"

namespace
{
const int kNumControls = 12;
const int kScoresControl = 12;
const int kNumBindings = 15; // the controls that press a key
#if defined(__vita__)
const int kGas = 15;
const int kBrake = 16;
const int kNumPadBindings = 17;
#else
const int kNumPadBindings = 15;
#endif
// As the controls menu's (port/src/menu.cpp)
const DWORD kDefaultKeys[kNumBindings] = {DIK_UP, DIK_DOWN, DIK_LEFT, DIK_RIGHT, DIK_LCONTROL, DIK_RETURN, DIK_SPACE, DIK_Z,
                                          DIK_X, DIK_C, DIK_LMENU, DIK_RSHIFT, DIK_TAB, DIK_F1, DIK_F2};
// Forward, backward, left, right (the left stick), attack, enter/exit, jump/handbrake, previous and next weapon,
// special 1 to 3, scores (Back, fixed: the capture takes Back as cancel), the stations (the d-pad's left and right).
#if defined(__vita__)
// The Vita has no triggers, L3 or R3. ATTACK on R, under the finger as the thumb aims, and GAS too: in a vehicle R is the
// pedal's, ATTACK's second input Cross fires its gun. L brakes, and is PREVIOUS WEAPON on foot (the d-pad's down in a
// vehicle), NEXT WEAPON the d-pad's up; LOOK AROUND (special 2) on Select, which SCORES has no use for without a network
// game; special 3 does nothing in the game.
const int kDefaultPad[kNumPadBindings] = {kStickUp, kStickDown, kStickLeft, kStickRight, 5, 3, 1, 4, kPadUp, 2, 6, -1, -1,
                                          kPadLeft, kPadRight, 5, 4};
const int kDefaultPad2[kNumPadBindings] = {-1, -1, -1, -1, 0, -1, -1, kPadDown, -1, -1, -1, -1, -1, -1, -1, -1, -1};
// The pad bindings saved before this version are the defaults again, once: 2, the d-pad's codes were the stick's too; 3,
// Cross was ATTACK and R swapped with it on foot.
const DWORD kPadBindingsVersion = 3;
#else
const int kDefaultPad[kNumPadBindings] = {kStickUp, kStickDown, kStickLeft, kStickRight, 0, 3, 1, 4, 5, 2, 10, 11, 6, kPadLeft, kPadRight};
const int kDefaultPad2[kNumPadBindings] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
// The pad bindings saved before this version are the defaults again, once: the d-pad's codes were the stick's too.
const DWORD kPadBindingsVersion = 2;
#endif
// W, S, A, D, F and E by position.
const int kDefaultAlt[kNumBindings] = {DIK_W, DIK_S, DIK_A, DIK_D, kMouseCode + SDL_BUTTON_LEFT, DIK_F, 0,
                                       kWheelUpCode, kWheelDownCode, DIK_E, 0, 0, 0, 0, 0};
const Sint16 kThreshold = 24000;

// The bindings that press their keyboard key in game: all but SCORES.
bool Presses(int control)
{
    return control != kScoresControl;
}

const int kMaxGamepads = 8;
SDL_Gamepad* sGamepads[kMaxGamepads];
int sNumGamepads;
SDL_Gamepad* sActivePad; // the last to give an input
// Each open pad's axes as last reported: an axis is an input when it crosses the threshold, not when its first report
// finds it beyond (a resting trigger or a worn stick).
Sint16 sAxisLast[kMaxGamepads][SDL_GAMEPAD_AXIS_COUNT];
enum Mode
{
    kKeyboardMode,
    kPadMode,
    kMouseMode,
};
Mode sMode; // the device that gave the last input
bool sHeld[kNumBindings];
DWORD sHeldKey[kNumBindings];
bool sPrevCode[256];
int sCapturedKey = -1;
int sCapturedPad = -1;
bool sMigrated;
bool sMenuBlocked; // back from a game with a button or W, A, S or D still down: the menus wait for its release
bool sAccelHeld; // RT held since the player drove or was getting into a vehicle: it attacks once pressed again
bool sMouseAims; // the mouse was used in game after the pad
bool sBackScores; // Back held in a network game's round
bool sKeyDown[256]; // by DIK code
unsigned sButtonsDown; // bit n: SDL mouse button n
int sAlt[kNumBindings];
bool sAltRead;
int sPad[kNumPadBindings]; // pad_<n>, read once: port_UpdatePad wants them several times a frame
int sPad2[kNumPadBindings]; // pad2_<n>, a second input of the player's choice
bool sPadRead;
int sWheelCode; // a wheel notch holds its control down for two steps
unsigned sWheelUntil;
SDL_Gamepad* sRumblePad; // shaking (port_Rumble) until sRumbleEnd, in SDL ticks
float sRumbleStrength;
Uint64 sRumbleEnd;

const SDL_GamepadButton kButtons[] = {SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_WEST,
                                      SDL_GAMEPAD_BUTTON_NORTH, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,
                                      SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_BUTTON_BACK,
                                      SDL_GAMEPAD_BUTTON_START, SDL_GAMEPAD_BUTTON_LEFT_STICK,
                                      SDL_GAMEPAD_BUTTON_RIGHT_STICK};

// While set (port_UpdatePad, where the pads cannot change), each button and axis is read from SDL once:
// every read takes SDL's locks, system calls on the 3DS.
bool sPadCache;
Uint32 sButtonRead, sButtonDown, sAxisRead;
Sint16 sAxisValue[SDL_GAMEPAD_AXIS_COUNT];
static_assert(SDL_GAMEPAD_BUTTON_COUNT <= 32, "one bit per button");

bool ReadButton(SDL_GamepadButton b)
{
    for (int i = 0; i < sNumGamepads; i++)
    {
        if (SDL_GetGamepadButton(sGamepads[i], b))
        {
            return true;
        }
    }
    return false;
}

bool Button(SDL_GamepadButton b)
{
    if (!sPadCache || b < 0 || b >= SDL_GAMEPAD_BUTTON_COUNT)
    {
        return ReadButton(b);
    }
    const Uint32 bit = 1u << b;
    if (!(sButtonRead & bit))
    {
        sButtonRead |= bit;
        sButtonDown = ReadButton(b) ? sButtonDown | bit : sButtonDown & ~bit;
    }
    return (sButtonDown & bit) != 0;
}

Sint16 Axis(SDL_GamepadAxis a)
{
    if (!sPadCache || a < 0 || a >= SDL_GAMEPAD_AXIS_COUNT)
    {
        return sActivePad ? SDL_GetGamepadAxis(sActivePad, a) : 0;
    }
    if (!(sAxisRead & (1u << a)))
    {
        sAxisRead |= 1u << a;
        sAxisValue[a] = sActivePad ? SDL_GetGamepadAxis(sActivePad, a) : 0;
    }
    return sAxisValue[a];
}

// The pad's input makes it the active one, if it is one of ours.
bool PadInput(SDL_JoystickID id)
{
    SDL_Gamepad* pPad = SDL_GetGamepadFromID(id);
    for (int i = 0; i < sNumGamepads; i++)
    {
        if (sGamepads[i] == pPad)
        {
            sActivePad = pPad;
            return true;
        }
    }
    return false;
}

bool IsStick(int code)
{
    return code >= kStickLeft && code <= kStickDown;
}

// How far the left stick points the way of a stick code, -32767 to 32768.
int StickToward(int code)
{
    const int x = Axis(SDL_GAMEPAD_AXIS_LEFTX);
    const int y = Axis(SDL_GAMEPAD_AXIS_LEFTY); // down positive
    return code == kStickLeft ? -x : (code == kStickRight ? x : (code == kStickUp ? -y : y));
}

bool CodeDown(int code)
{
    if (code >= 0 && code < 10)
    {
        return Button(kButtons[code]);
    }
    switch (code)
    {
        case 10:
            return Axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > kThreshold / 2;
        case 11:
            return Axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > kThreshold / 2;
        case kPadLeft:
            return Button(SDL_GAMEPAD_BUTTON_DPAD_LEFT);
        case kPadRight:
            return Button(SDL_GAMEPAD_BUTTON_DPAD_RIGHT);
        case kPadUp:
            return Button(SDL_GAMEPAD_BUTTON_DPAD_UP);
        case kPadDown:
            return Button(SDL_GAMEPAD_BUTTON_DPAD_DOWN);
        case kStickLeft:
        case kStickRight:
        case kStickUp:
        case kStickDown:
            return StickToward(code) > kThreshold;
        default:
            return false;
    }
}

// A menu's direction (a d-pad code): the d-pad's or the stick's, whatever the bindings.
bool DirDown(int dpad)
{
    return CodeDown(dpad) || CodeDown(dpad - kPadLeft + kStickLeft);
}

// A control's pad inputs: slot 0 its own, 1 its second; -1 for none.
int PadCode(int control, int slot)
{
    return slot ? port_GetPadBinding2(control) : port_GetPadBinding(control);
}

// Whether either of a control's pad inputs is that code.
bool Uses(int control, int code)
{
    return port_GetPadBinding(control) == code || port_GetPadBinding2(control) == code;
}

// The more of a control's two pad inputs, each as amount has it (0 to 1).
template <typename F>
float Most(int control, F amount)
{
    const float a = amount(PadCode(control, 0));
    const float b = amount(PadCode(control, 1));
    return a > b ? a : b;
}

bool OpenControlKey(HKEY* phKey)
{
    return RegCreateKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\DMA Design Ltd\\GTA2\\Control", 0, NULL, 0, KEY_ALL_ACCESS,
                           NULL, phKey, NULL) == ERROR_SUCCESS;
}

bool ReadValue(HKEY hKey, const char* name, DWORD* pValue)
{
    DWORD size = sizeof(*pValue);
    return RegQueryValueExA(hKey, name, NULL, NULL, reinterpret_cast<BYTE*>(pValue), &size) == ERROR_SUCCESS;
}

void WriteValue(HKEY hKey, const char* name, DWORD value)
{
    RegSetValueExA(hKey, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&value), sizeof(value));
}

// GTA2 Manager stored a pad binding in the control's own value (bit 15 set); it moves to pad_<n>.
void MigrateBindings()
{
    sMigrated = true;
    HKEY hKey;
    if (!OpenControlKey(&hKey))
    {
        return;
    }
    for (int i = 0; i < kNumControls; i++)
    {
        char name[8];
        char padName[8];
        sprintf(name, "%d", i);
        sprintf(padName, "pad_%d", i);
        DWORD value;
        if (ReadValue(hKey, name, &value) && (value & 0x8000))
        {
            WriteValue(hKey, padName, value & 0xFF);
            WriteValue(hKey, name, kDefaultKeys[i]);
        }
    }
    RegCloseKey(hKey);
}

// format: the value's name, with %d for the control.
DWORD ReadControl(const char* format, int control, DWORD value)
{
    HKEY hKey;
    if (OpenControlKey(&hKey))
    {
        char name[16];
        sprintf(name, format, control);
        ReadValue(hKey, name, &value);
        RegCloseKey(hKey);
    }
    return value;
}

void WriteControl(const char* format, int control, DWORD value)
{
    HKEY hKey;
    if (OpenControlKey(&hKey))
    {
        char name[16];
        sprintf(name, format, control);
        WriteValue(hKey, name, value);
        RegCloseKey(hKey);
    }
}

// Read in every message loop poll (port_UpdatePad): from the registry again only once it changed.
DWORD KeyFor(int control)
{
    static DWORD sKeys[kNumBindings];
    static unsigned sKeysGeneration;
    static bool sKeysRead;
    if (!sKeysRead || sKeysGeneration != port_RegistryGeneration())
    {
        for (int i = 0; i < kNumBindings; i++)
        {
            sKeys[i] = ReadControl("%d", i, kDefaultKeys[i]) & 0xFF;
        }
        sKeysRead = true;
        sKeysGeneration = port_RegistryGeneration();
    }
    return sKeys[control];
}

bool AltDown(int control)
{
    const int code = port_GetAltBinding(control);
    if (code > 0 && code < 256)
    {
        return sKeyDown[code];
    }
    if (code > kMouseCode && code < kWheelUpCode)
    {
        return (sButtonsDown >> (code - kMouseCode)) & 1;
    }
    return code >= kWheelUpCode && code == sWheelCode && port_FrameCount() < sWheelUntil;
}

void Press(int control, bool down)
{
    if (sHeld[control] == down)
    {
        return;
    }
    sHeld[control] = down;
    if (down)
    {
        sHeldKey[control] = KeyFor(control);
    }
    port_PushKey(sHeldKey[control], down);
}

void Tap(DWORD dik)
{
    port_PushKey(dik, true);
    port_PushKey(dik, false);
}

// In a vehicle the triggers and the stick count past these, and give the physics how far past.
const Sint16 kTriggerDeadZone = 2600;
const Sint16 kStickDeadZone = 8192;
float sCarForward = 1.0f;
float sCarBackward = 1.0f;
float sCarSteer = 1.0f;

// 0 at the dead zone, 1 at the end of the travel.
float Beyond(int value, Sint16 deadZone)
{
    const float t = ((value < 0 ? -value : value) - deadZone) / static_cast<float>(32767 - deadZone);
    return t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
}

// A code's part of the way past a dead zone, 0 to 1: a stick direction or a trigger as far as it is pushed, a button whole.
float CodeAmount(int code, Sint16 deadZone)
{
    if (IsStick(code) || code == 10 || code == 11)
    {
        const int v = IsStick(code) ? StickToward(code) : Axis(code == 10 ? SDL_GAMEPAD_AXIS_LEFT_TRIGGER : SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
        return v > deadZone ? Beyond(v, deadZone) : 0.0f;
    }
    return CodeDown(code) ? 1.0f : 0.0f;
}

// Where a code starts to count in a vehicle.
Sint16 DeadZone(int code)
{
    return IsStick(code) ? kStickDeadZone : kTriggerDeadZone;
}

// A vehicle's accelerator (FORWARD) or brake (BACKWARD), 0 to 1. The Vita's: GAS's or BRAKE's inputs (R and L by
// default), and with DRIVING's CLASSIC FORWARD's or BACKWARD's too (the left stick's up and down by default), each as far
// as it is pushed. Elsewhere RT and LT as far as pressed, and FORWARD's and BACKWARD's own d-pad direction or button: not
// a stick direction, the stick steering, so pushed aslant it doesn't accelerate.
float Pedal(bool brake)
{
    const int control = brake ? 1 : 0;
#if defined(__vita__)
    const auto amount = [](int code) { return CodeAmount(code, DeadZone(code)); };
    const float pedal = Most(brake ? kBrake : kGas, amount);
    const float move = port_VitaDriving() == 0 ? Most(control, amount) : 0.0f;
    return pedal > move ? pedal : move;
#else
    const float trigger = CodeAmount(brake ? 10 : 11, kTriggerDeadZone);
    return Most(control, [](int code) { return !IsStick(code) && CodeDown(code) ? 1.0f : 0.0f; }) > 0.0f ? 1.0f : trigger;
#endif
}

// The pad code that presses a control in a vehicle in place of its own: on the Vita, none for GAS's and BRAKE's inputs,
// the pedals' there (ATTACK's and PREVIOUS WEAPON's R and L by default, which their second inputs stand for).
int CarCode(int code)
{
#if defined(__vita__)
    return code >= 0 && (Uses(kGas, code) || Uses(kBrake, code)) ? -1 : code;
#else
    return code;
#endif
}

// LEFT's or RIGHT's part of the steering, 0 to 1: its own input in a vehicle (the left stick's left or right by default,
// as far as it is pushed).
float Steer(int control)
{
    return Most(control,
                [](int code)
                {
                    code = CarCode(code);
                    return CodeAmount(code, DeadZone(code));
                });
}

// The button a vehicle's accelerator is on, held from the vehicle so its own control waits for its release (as RT with
// TWIN STICK); -1 if none.
int AccelCode()
{
#if defined(__vita__)
    const int gas = PadCode(kGas, 0) >= 0 && PadCode(kGas, 0) < 12 ? PadCode(kGas, 0) : PadCode(kGas, 1);
    return gas >= 0 && gas < 12 ? gas : -1;
#else
    return 11;
#endif
}

// FORWARD's or BACKWARD's pad input that leaves the vehicle's pedals to Pedal: the d-pad's or the stick's, or none. Bound
// to another button, it drives with its bindings alone and the triggers are their own controls' (not on the Vita, whose
// pedals are GAS and BRAKE whatever the bindings).
bool KeepsPedals(int code)
{
#if defined(__vita__)
    (void)code;
    return true;
#else
    return code < 0 || (code >= kPadLeft && code <= kStickDown);
#endif
}

// In a vehicle: FORWARD and BACKWARD are the pedals (Pedal), LEFT and RIGHT steer with their own inputs (Steer), the
// other controls as on foot but for the pedals' inputs (CarCode). Elsewhere than on the Vita the triggers' own controls
// give them up, SPECIAL 2 (the camera pan) to L3 if no control uses it.
bool CarPadDown(int control, int code, bool l3Free)
{
    if (control < 2)
    {
        return Pedal(control == 1) > 0.0f;
    }
    if (control < 4)
    {
        return Steer(control) > 0.0f;
    }
    code = CarCode(code);
#if !defined(__vita__)
    if (code == 10 || code == 11)
    {
        return control == 10 && l3Free && CodeDown(8);
    }
#else
    (void)l3Free;
#endif
    return CodeDown(code);
}

// A stick within its dead zone (a quarter of its range) is centred.
void Stick(SDL_GamepadAxis x, SDL_GamepadAxis y, float* pX, float* pY)
{
    *pX = Axis(x) / 32768.0f;
    *pY = Axis(y) / 32768.0f;
    if (*pX * *pX + *pY * *pY < 0.25f * 0.25f)
    {
        *pX = *pY = 0.0f;
    }
}
} // namespace

// TWIN STICK on foot: the movement controls' own inputs move (both pad inputs and the second key), a stick direction as
// far as the stick is pushed (out of its round dead zone), a button, the d-pad or a key whole; the right stick aims.
bool port_TwinStickInput(float* pMoveX, float* pMoveY, float* pAimX, float* pAimY)
{
    float x, y;
    Stick(SDL_GAMEPAD_AXIS_LEFTX, SDL_GAMEPAD_AXIS_LEFTY, &x, &y);
    const auto move = [x, y](int control)
    {
        const float v = Most(control,
                             [x, y](int code)
                             {
                                 const float s = code == kStickLeft ? -x : (code == kStickRight ? x : (code == kStickUp ? -y : y));
                                 return IsStick(code) ? (s > 0.0f ? s : 0.0f) : (CodeDown(code) ? 1.0f : 0.0f);
                             });
        return v > 0.0f ? v : (AltDown(control) ? 1.0f : 0.0f);
    };
    *pMoveX = move(3) - move(2);
    *pMoveY = move(1) - move(0);
    Stick(SDL_GAMEPAD_AXIS_RIGHTX, SDL_GAMEPAD_AXIS_RIGHTY, pAimX, pAimY);
    return sMouseAims;
}

void port_PadVehicleInput(float* pForward, float* pBackward, float* pSteer)
{
    *pForward = sCarForward;
    *pBackward = sCarBackward;
    *pSteer = sCarSteer;
}

// TWIN STICK on foot, with SPECIAL 2 on its default LT: LT looks further instead.
static bool LtLooks()
{
    return port_TwinStick() == 1 && Uses(10, 10);
}

bool port_LookFurther()
{
    bool r3 = CodeDown(9);
    for (int i = 0; i < kNumBindings; i++)
    {
        r3 = r3 && (!Presses(i) || !Uses(i, 9));
    }
    return sKeyDown[DIK_LSHIFT] || r3 || (LtLooks() && CodeDown(10));
}

// The gamepads not open yet, or only those whose name contains $GTA2_GAMEPAD.
void port_OpenGamepad()
{
    const char* wanted = getenv("GTA2_GAMEPAD");
    int count = 0;
    SDL_JoystickID* pIds = SDL_GetGamepads(&count);
    for (int i = 0; pIds && i < count && sNumGamepads < kMaxGamepads; i++)
    {
        const char* name = SDL_GetGamepadNameForID(pIds[i]);
        if (!SDL_GetGamepadFromID(pIds[i]) && (!wanted || (name && SDL_strcasestr(name, wanted))))
        {
            if (SDL_Gamepad* pPad = SDL_OpenGamepad(pIds[i]))
            {
                for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; a++)
                {
                    sAxisLast[sNumGamepads][a] = SDL_GetGamepadAxis(pPad, static_cast<SDL_GamepadAxis>(a));
                }
                sGamepads[sNumGamepads++] = pPad;
                sActivePad = sActivePad ? sActivePad : pPad;
            }
        }
    }
    SDL_free(pIds);
}

// Whether the pads or the second keys hold a control down (0 forward to 11 special 3), as the game gets it.
bool port_ControlHeld(int control)
{
    return control >= 0 && control < kNumControls && sHeld[control];
}

bool port_PadMode()
{
#if defined(__vita__)
    // The Vita's buttons are its only keys: the touch screen, the mouse in the menus, leaves their hints.
    return true;
#else
    return sMode == kPadMode;
#endif
}

SDL_Gamepad* port_ActivePad()
{
    return sActivePad;
}

void port_Rumble(float low, float high, int ms)
{
    const Uint64 now = SDL_GetTicks();
    const float strength = low > high ? low : high;
    // The shake playing goes on unless this one is clearly stronger, or it has less than half this one's time left.
    if (!sActivePad || (sActivePad == sRumblePad && now < sRumbleEnd && strength < sRumbleStrength * 1.2f &&
                        sRumbleEnd - now > static_cast<Uint64>(ms / 2)))
    {
        return;
    }
    if (sRumblePad != sActivePad)
    {
        port_StopRumble();
    }
    SDL_RumbleGamepad(sActivePad, static_cast<Uint16>(low * 0xFFFF), static_cast<Uint16>(high * 0xFFFF), static_cast<Uint32>(ms));
    sRumblePad = sActivePad;
    sRumbleStrength = strength;
    sRumbleEnd = now + ms;
}

void port_StopRumble()
{
    if (sRumblePad && SDL_GetTicks() < sRumbleEnd)
    {
        SDL_RumbleGamepad(sRumblePad, 0, 0, 0);
    }
    sRumblePad = NULL;
}

bool port_MouseMode()
{
    return sMode == kMouseMode;
}

int port_GetPadBinding(int control)
{
    if (!sPadRead)
    {
        if (!sMigrated)
        {
            MigrateBindings();
        }
        sPadRead = true;
        // Saved before an older kPadBindingsVersion: the defaults again, once.
        const bool reset = ReadControl("pad_version", 0, 0) < kPadBindingsVersion;
        for (int i = 0; i < kNumPadBindings; i++)
        {
            const DWORD first = static_cast<DWORD>(kDefaultPad[i]);
            const DWORD second = static_cast<DWORD>(kDefaultPad2[i]);
            sPad[i] = static_cast<int>(reset ? first : ReadControl("pad_%d", i, first));
            sPad2[i] = static_cast<int>(reset ? second : ReadControl("pad2_%d", i, second));
            if (reset)
            {
                WriteControl("pad_%d", i, static_cast<DWORD>(sPad[i]));
                WriteControl("pad2_%d", i, static_cast<DWORD>(sPad2[i]));
            }
        }
        if (reset)
        {
            WriteControl("pad_version", 0, kPadBindingsVersion);
#if defined(__vita__)
            port_VitaResetControlSettings();
#endif
        }
    }
    return sPad[control];
}

void port_SetPadBinding(int control, int code)
{
    port_GetPadBinding(control);
    sPad[control] = code;
    WriteControl("pad_%d", control, static_cast<DWORD>(code));
}

int port_DefaultPadBinding(int control)
{
    return kDefaultPad[control];
}

int port_DefaultPadBinding2(int control)
{
    return kDefaultPad2[control];
}

int port_GetPadBinding2(int control)
{
    port_GetPadBinding(control);
    return sPad2[control];
}

void port_SetPadBinding2(int control, int code)
{
    port_GetPadBinding(control);
    sPad2[control] = code;
    WriteControl("pad2_%d", control, static_cast<DWORD>(code));
}

int port_GetAltBinding(int control)
{
    if (!sAltRead)
    {
        sAltRead = true;
        const DWORD kUnsaved = 0xFFFFFFFF;
        bool unsaved[kNumBindings];
        for (int i = 0; i < kNumBindings; i++)
        {
            const DWORD saved = ReadControl("alt_%d", i, kUnsaved);
            unsaved[i] = saved == kUnsaved;
            sAlt[i] = static_cast<int>(unsaved[i] ? static_cast<DWORD>(kDefaultAlt[i]) : saved);
        }
        // A default the player already uses on another control stays unbound.
        for (int i = 0; i < kNumBindings; i++)
        {
            for (int j = 0; unsaved[i] && sAlt[i] && j < kNumBindings; j++)
            {
                if (j != i && (sAlt[j] == sAlt[i] || static_cast<int>(KeyFor(j)) == sAlt[i]))
                {
                    sAlt[i] = 0;
                }
            }
        }
    }
    return sAlt[control];
}

void port_SetAltBinding(int control, int code)
{
    port_GetAltBinding(control);
    sAlt[control] = code;
    WriteControl("alt_%d", control, static_cast<DWORD>(code));
}

int port_DefaultAltBinding(int control)
{
    return kDefaultAlt[control];
}

bool port_AltKeyInGame(DWORD dik)
{
    if (!port_GameRunning() || port_QuitMessageShown() || port_ChatTyping())
    {
        return false;
    }
    bool alt = false;
    for (int i = 0; i < kNumBindings; i++)
    {
        if (Presses(i) && KeyFor(i) == dik)
        {
            return false;
        }
        alt = alt || (Presses(i) && port_GetAltBinding(i) == static_cast<int>(dik));
    }
    return alt;
}

bool port_ScoresKeyInGame(DWORD dik)
{
    if (!port_NetRoundPad() || port_QuitMessageShown())
    {
        return false;
    }
    const int alt = port_GetAltBinding(kScoresControl);
    return dik == KeyFor(kScoresControl) || (alt > 0 && alt < 256 && dik == static_cast<DWORD>(alt));
}

bool port_ScoresHeld()
{
    if (!port_GameRunning() || port_QuitMessageShown() || port_ChatTyping())
    {
        return false;
    }
    return sKeyDown[KeyFor(kScoresControl)] || AltDown(kScoresControl) || sBackScores;
}

void port_CaptureStart()
{
    sCapturedKey = -1;
    sCapturedPad = -1;
}

int port_CapturedKey()
{
    return sCapturedKey;
}

int port_CapturedPad()
{
    return sCapturedPad;
}

void port_AddPadMenuKeys(BYTE* pKeys)
{
    if (sMenuBlocked)
    {
        return;
    }
    const struct
    {
        bool mDown;
        DWORD mDik;
    } keys[] = {
        {DirDown(kPadUp), DIK_UP},
        {DirDown(kPadDown), DIK_DOWN},
        {DirDown(kPadLeft), DIK_LEFT},
        {DirDown(kPadRight), DIK_RIGHT},
        {Button(SDL_GAMEPAD_BUTTON_SOUTH) || Button(SDL_GAMEPAD_BUTTON_START), DIK_RETURN},
        {Button(SDL_GAMEPAD_BUTTON_EAST) || Button(SDL_GAMEPAD_BUTTON_BACK), DIK_ESCAPE},
        {Button(SDL_GAMEPAD_BUTTON_WEST), DIK_DELETE},
        // The frontend's LOAD GAME changes city with them.
        {!port_GameRunning() && Button(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER), DIK_PRIOR},
        {!port_GameRunning() && Button(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER), DIK_NEXT},
    };
    for (const auto& k : keys)
    {
        if (k.mDown)
        {
            pKeys[k.mDik] = 0x80;
        }
    }
    // W, S, A and D by position as the arrows, whatever the controls.
    const DWORD kMoveKeys[4][2] = {{DIK_W, DIK_UP}, {DIK_S, DIK_DOWN}, {DIK_A, DIK_LEFT}, {DIK_D, DIK_RIGHT}};
    for (int i = 0; i < 4 && port_FrontendActive() && !port_FrontendTyping(); i++)
    {
        pKeys[kMoveKeys[i][1]] |= pKeys[kMoveKeys[i][0]] & 0x80;
    }
}

void port_PadEvent(const SDL_Event& e)
{
    switch (e.type)
    {
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP:
        {
            const DWORD dik = port_DikFromScancode(e.key.scancode);
            sKeyDown[dik] = dik && e.key.down;
            if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat)
            {
                sMode = kKeyboardMode;
                sCapturedKey = static_cast<int>(dik);
            }
            break;
        }
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            memset(sKeyDown, 0, sizeof(sKeyDown));
            sButtonsDown = 0;
            break;
        case SDL_EVENT_GAMEPAD_ADDED:
            port_OpenGamepad();
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            for (int i = 0; i < sNumGamepads; i++)
            {
                if (SDL_GetGamepadID(sGamepads[i]) == e.gdevice.which)
                {
                    SDL_Gamepad* pPad = sGamepads[i];
                    sGamepads[i] = sGamepads[--sNumGamepads];
                    memcpy(sAxisLast[i], sAxisLast[sNumGamepads], sizeof(sAxisLast[i]));
                    sActivePad = sActivePad == pPad ? (sNumGamepads ? sGamepads[0] : NULL) : sActivePad;
                    sRumblePad = sRumblePad == pPad ? NULL : sRumblePad;
                    SDL_CloseGamepad(pPad);
                    break;
                }
            }
            break;
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
            if (PadInput(e.gbutton.which))
            {
                sMode = kPadMode;
                sMouseAims = false;
            }
            break;
        case SDL_EVENT_GAMEPAD_AXIS_MOTION:
            for (int i = 0; i < sNumGamepads && e.gaxis.axis < SDL_GAMEPAD_AXIS_COUNT; i++)
            {
                if (SDL_GetGamepadID(sGamepads[i]) != e.gaxis.which)
                {
                    continue;
                }
                Sint16& last = sAxisLast[i][e.gaxis.axis];
                const bool crossed = last <= kThreshold && last >= -kThreshold && (e.gaxis.value > kThreshold || e.gaxis.value < -kThreshold);
                last = e.gaxis.value;
                if (crossed && PadInput(e.gaxis.which))
                {
                    sMode = kPadMode;
                    sMouseAims = false;
                }
            }
            break;
        case SDL_EVENT_MOUSE_MOTION:
            if (e.motion.xrel != 0 || e.motion.yrel != 0)
            {
                sMode = kMouseMode;
                sMouseAims = sMouseAims || port_GameRunning();
            }
            break;
        case SDL_EVENT_MOUSE_WHEEL:
            if (e.wheel.y != 0.0f)
            {
                const int code = (e.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -e.wheel.y : e.wheel.y) > 0 ? kWheelUpCode : kWheelDownCode;
                sCapturedKey = code;
                if (port_GameRunning() && port_FrameCount() > sWheelUntil)
                {
                    sWheelCode = code;
                    sWheelUntil = port_FrameCount() + 2;
                }
            }
            sMode = kMouseMode;
            sMouseAims = sMouseAims || port_GameRunning();
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            sButtonsDown |= 1u << (e.button.button & 31);
            sCapturedKey = kMouseCode + e.button.button;
            sMode = kMouseMode;
            sMouseAims = sMouseAims || port_GameRunning();
            break;
        case SDL_EVENT_MOUSE_BUTTON_UP:
            sButtonsDown &= ~(1u << (e.button.button & 31));
            break;
        default:
            break;
    }
}

void port_UpdatePad()
{
    struct PadCache
    {
        PadCache()
        {
            sPadCache = true;
            sButtonRead = 0;
            sAxisRead = 0;
        }
        ~PadCache() { sPadCache = false; }
    } cache;
    if (sRumblePad && !port_RumbleAllowed())
    {
        port_StopRumble();
    }
    // New presses: the pad is the last device used, as when its events come too late for the input they make (a
    // pad's first press as it connects); and for binding capture (Start too, which cancels it: PortMenu::UpdateCapture).
    int codes[12 + 8];
    int n = 0;
    for (int c = 0; c < 12; c++)
    {
        codes[n++] = c;
    }
    for (int c = kPadLeft; c <= kStickDown; c++)
    {
        codes[n++] = c;
    }
    for (int i = 0; i < n; i++)
    {
        const int code = codes[i];
        const bool down = CodeDown(code);
        if (down && !sPrevCode[code])
        {
            sMode = kPadMode;
            sMouseAims = false;
        }
        if (down && !sPrevCode[code] && sCapturedPad < 0)
        {
            sCapturedPad = code;
        }
        sPrevCode[code] = down;
    }

    const bool start = Button(SDL_GAMEPAD_BUTTON_START);
    const bool a = Button(SDL_GAMEPAD_BUTTON_SOUTH);
    const bool b = Button(SDL_GAMEPAD_BUTTON_EAST);
    const bool padX = Button(SDL_GAMEPAD_BUTTON_WEST);
    const bool back = Button(SDL_GAMEPAD_BUTTON_BACK);
    static bool sPrevStart;
    static bool sPrevA;
    static bool sPrevB;
    static bool sPrevX;
    static bool sPrevBack;

    const bool inGame = port_GameRunning();
    static bool sWasInGame;
    if (sWasInGame && !inGame)
    {
        sMenuBlocked = true;
    }
    sWasInGame = inGame;
    if (sMenuBlocked)
    {
        bool anyDown = false;
        for (int i = 0; i < n; i++)
        {
            anyDown |= CodeDown(codes[i]);
        }
        anyDown |= sKeyDown[DIK_W] || sKeyDown[DIK_S] || sKeyDown[DIK_A] || sKeyDown[DIK_D];
        sMenuBlocked = anyDown;
    }
    const bool quitShown = inGame && port_QuitMessageShown();
    const int roundPad = inGame && !quitShown ? port_NetRoundPad() : 0;
    const bool roundMenu = roundPad == 2;
    const bool gameListens = inGame && !quitShown && !roundMenu;
    const bool chatting = inGame && port_ChatTyping(); // W, A, S, D and F type: they are no controls' second keys then
    const int twin = inGame && !quitShown ? port_TwinStick() : 0;
    // RT both accelerates and, on foot in TWIN STICK, fires: held from a car or while getting in one, it stays the
    // accelerator until released, so the player doesn't shoot as he gets in or out.
    sAccelHeld = CodeDown(AccelCode()) && (sAccelHeld || port_Driving() || port_EnteringCar());
    // The vehicle's triggers, unless FORWARD or BACKWARD has a pad input of the player's choice; how far they and the
    // stick press only in single player, as a network game's server gets the input bits alone.
    const bool car = inGame && !quitShown && port_InVehicle() && KeepsPedals(PadCode(0, 0)) && KeepsPedals(PadCode(0, 1)) &&
                     KeepsPedals(PadCode(1, 0)) && KeepsPedals(PadCode(1, 1));
    const bool analog = car && port_Driving();
    bool l3Free = true;
    for (int i = 0; i < kNumBindings; i++)
    {
        l3Free = l3Free && (!Presses(i) || !Uses(i, 8));
    }
    const bool lt = LtLooks();
    // TWIN STICK in a vehicle with a roof gun: RB fires, so the thumb stays on the aiming stick.
    const bool rbFires = twin == 2 && port_TwinStickAims() && Uses(8, 5) && CarCode(5) == 5;
#if defined(__vita__)
    // Out of the vehicle with GAS's button still held: its control on foot waits for its release, so R (ATTACK by
    // default) doesn't fire as the player gets out.
    const bool accelWaits = !car && sAccelHeld;
#else
    const bool accelWaits = false;
#endif
    const auto key = [](int control) { return sKeyDown[KeyFor(control)] || AltDown(control); };
    // How far the pedals and the steering go, given to the physics: whole with a key or a button, else as far as the
    // stick or the trigger is pushed past its dead zone.
    const float forward = Pedal(false);
    const float backward = Pedal(true);
    const float steer = key(2) || key(3) ? 1.0f : (Steer(2) > Steer(3) ? Steer(2) : Steer(3));
    sCarForward = !analog || key(0) || forward <= 0.0f ? 1.0f : forward;
    sCarBackward = !analog || key(1) || backward <= 0.0f ? 1.0f : backward;
    // From three fifths of the wheels' turn: less, a car at town speeds slides sideways without turning. A thumb on the
    // touch controls has no spring to hold a stick part way: from two fifths.
    SDL_Gamepad* pActive = port_ActivePad();
    const char* pName = pActive ? SDL_GetGamepadName(pActive) : NULL;
    const float least = pName && strcmp(pName, "Touch controls") == 0 ? 0.4f : 0.6f;
    sCarSteer = analog && steer > 0.0f && steer < 1.0f ? least + (1.0f - least) * steer : 1.0f;
    for (int i = 0; i < kNumBindings; i++)
    {
        if (!Presses(i))
        {
            continue;
        }
        // Either of its pad inputs presses it. TWIN STICK on foot: the movement controls' inputs and second keys move
        // (port_TwinStickInput), RT attacks.
        const bool move = twin == 1 && i < 4;
        bool pad = false;
        for (int slot = 0; slot < 2; slot++)
        {
            const int code = PadCode(i, slot);
            pad = pad || ((car ? CarPadDown(i, code, l3Free) : CodeDown(code) && !(twin == 1 && (code == 11 || (code == 10 && lt)))) &&
                          !(rbFires && code == 5) && !(accelWaits && code == AccelCode()));
        }
        const bool down = !move && (pad || (AltDown(i) && !chatting) || (twin == 1 && i == 4 && CodeDown(11) && !sAccelHeld) || (rbFires && i == 4 && CodeDown(5)));
        // A press begun in a menu, as the A that closes it, is the menu's: its control waits for the next one.
        static bool sMenuPress[kNumBindings];
        sMenuPress[i] = down && (!gameListens || sMenuPress[i]);
        // No station keys in a network game: it has no radio, and F1 is its READY.
        Press(i, down && !sMenuPress[i] && (i < kNumControls || !roundPad));
    }
    // The press a control waits for is that control's, not the pause menu's.
    const bool menuTaps = quitShown && !port_MenuCapturing();
    if (inGame)
    {
        if (start && !sPrevStart && !port_MenuCapturing())
        {
            Tap(DIK_ESCAPE);
        }
        if ((menuTaps || roundMenu) && a && !sPrevA)
        {
            Tap(DIK_RETURN);
        }
        bool backFree = true; // unless a control has it
        for (int i = 0; i < kNumBindings; i++)
        {
            backFree = backFree && (!Presses(i) || !Uses(i, 6));
        }
        // From a press in a network game's round, not one in a menu or a chat line
        sBackScores = (sBackScores || !sPrevBack) && back && roundPad && backFree;
        if (menuTaps && b && !sPrevB)
        {
            Tap(DIK_ESCAPE);
        }
        if (menuTaps && padX && !sPrevX)
        {
            Tap(DIK_DELETE); // the MAP's back to the player
        }
        // The pause menu's navigation; LB and RB change LOAD GAME's city.
        static bool sPrevDir[6];
        const int dirs[6] = {kPadUp, kPadDown, kPadLeft, kPadRight, 4, 5};
        const DWORD keys[6] = {DIK_UP, DIK_DOWN, DIK_LEFT, DIK_RIGHT, DIK_PRIOR, DIK_NEXT};
        for (int d = 0; d < 6; d++)
        {
            const bool down = d < 4 ? DirDown(dirs[d]) : CodeDown(dirs[d]);
            if ((menuTaps || (roundMenu && d < 2)) && down && !sPrevDir[d])
            {
                Tap(keys[d]);
            }
            sPrevDir[d] = down;
        }
    }
    sBackScores = sBackScores && inGame;
    sPrevStart = start;
    sPrevA = a;
    sPrevB = b;
    sPrevX = padX;
    sPrevBack = back;
}

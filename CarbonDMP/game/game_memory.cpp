#include "pch.h"

#include "game_memory.h"
#include <cstdint>

namespace
{
    constexpr uintptr_t WINDOW_HAS_LOST_FOCUS_ADDRESS = 0xAB0B3C;
    constexpr uintptr_t GAME_STATE_ADDRESS = 0xA99BBC;
    constexpr uintptr_t IS_IN_NIS_ADDRESS = 0xB42EBC;
    constexpr uintptr_t IS_GAMEPLAY_PAUSED_ADDRESS = 0xA8AD18;
    constexpr uintptr_t MENU_STATE_ADDRESS = 0xA9809C;
    constexpr uintptr_t PLAYER_ZONE_TYPE_ADDRESS = 0xA8BBD8;
}

namespace GameMemory
{
    bool HasWindowLostFocus()
    {
        return *reinterpret_cast<bool*>(
            WINDOW_HAS_LOST_FOCUS_ADDRESS
            );
    }

    int GetGameState()
    {
        return *reinterpret_cast<int*>(GAME_STATE_ADDRESS);
    }

    bool IsInNIS()
    {
        return *reinterpret_cast<bool*>(IS_IN_NIS_ADDRESS);
    }

    bool IsGameplayPaused()
    {
        return *reinterpret_cast<bool*>(IS_GAMEPLAY_PAUSED_ADDRESS);
    }

    // NOTE: despite the name, this is not a real menu state. The game
    // resets this value every frame and increments it once per UI object
    // it updates (NFSC.exe 0x5FCDC0), so it is only a per-frame object
    // count. The HUD can produce any value here during gameplay. Never
    // use it without also checking GetGameState().
    unsigned char GetMenuState()
    {
        return *reinterpret_cast<unsigned char*>(MENU_STATE_ADDRESS);
    }

    // Track zone the player's car is in, as used by the game itself to
    // put reverb on the engine sound (SFXCTL_Tunnel, NFSC.exe 0x5199A0):
    //   0 = none, 3 = tunnel, 4 = overpass, 5 = small overpass,
    //   7 = garage, 10 = dynamic
    //
    // Only updated while driving. It keeps its last value afterwards, so
    // it must be ignored outside of gameplay.
    int GetPlayerZoneType()
    {
        return *reinterpret_cast<int*>(PLAYER_ZONE_TYPE_ADDRESS);
    }
}
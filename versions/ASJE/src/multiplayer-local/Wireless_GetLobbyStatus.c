#include "game.h"
#include "m2c.h"

extern GameState *gState;
extern s32 gWirelessLobbyStatus;

/* Returns gWirelessLobbyStatus if a wireless session exists, else 0; read every frame by main. Exact role unknown,
 * the lobby resets the value to 0. */
s32 Wireless_GetLobbyStatus(void) {
    if ((s32) gState->wirelessSession != 0) {
        return gWirelessLobbyStatus;
    }
    return 0;
}

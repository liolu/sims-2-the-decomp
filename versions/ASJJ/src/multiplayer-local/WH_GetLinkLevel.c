#include "m2c.h"

M2C_UNK WM_GetLinkLevel();

/* Returns the wireless reception quality, used by the signal icon of the lobby and the multiplayer games. */
void WH_GetLinkLevel(void) {
    WM_GetLinkLevel();
}

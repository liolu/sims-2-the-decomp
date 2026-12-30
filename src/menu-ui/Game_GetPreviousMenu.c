#include "m2c.h"

/* Returns the parameters of the previous menu of screenIndex screenIndex (gGame+0xDB0, 0x20 bytes per
 * screenIndex). */
s32 Game_GetPreviousMenu(s32 game, s32 screenIndex) {
    return game + 0xDB0 + (screenIndex << 5);
}

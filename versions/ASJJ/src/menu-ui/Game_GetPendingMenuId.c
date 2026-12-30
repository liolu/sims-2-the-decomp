#include "m2c.h"

/* Returns the number of the menu waiting to open on screenIndex screenIndex, 0x32 = none. */
s32 Game_GetPendingMenuId(s32 game, s32 screenIndex) {
    return M2C_FIELD((game + (screenIndex << 5)), s32 *, 0xDF0);
}

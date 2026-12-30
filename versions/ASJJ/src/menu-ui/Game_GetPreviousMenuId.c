#include "m2c.h"

/* Returns the number of the previous menu of screenIndex screenIndex. */
s32 Game_GetPreviousMenuId(s32 game, s32 screenIndex) {
    return M2C_FIELD((game + (screenIndex << 5)), s32 *, 0xDB0);
}

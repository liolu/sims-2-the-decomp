#include "m2c.h"

M2C_UNK SpriteGroup_SetFlag1(s32, M2C_UNK);

/* Hides all the sprites of group +8 of the page before another one replaces it. */
void CCreateASimMenu_Close(s32 arg0) {
    SpriteGroup_SetFlag1(arg0 + 8, 0);
}

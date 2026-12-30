#include "m2c.h"

extern s32 gScreenStackDepth;
extern M2C_UNK gScreenStack;
extern s32 gScreen;

/* Restores the previously pushed current screen (gScreen) and decreases the stack depth gScreenStackDepth. */
void Screen_PopCurrent(void) {
    s32 depth;

    depth             = gScreenStackDepth - 1;
    gScreenStackDepth = depth;
    gScreen           = *((M2C_UNK *) ((s8 *) &gScreenStack + (depth * 4)));
}

/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern s32 gScreenStackDepth;
extern M2C_UNK gScreenStack;
extern s32 gScreen;

/* Pushes the current screen onto gScreenStack then selects screen screen: 0 = main, 1 = secondary. */
void Screen_PushCurrent(s32 screen) {
    s32 screenStackDepth;

    screenStackDepth                                               = gScreenStackDepth;
    gScreenStackDepth                                              = screenStackDepth + 1;
    *((M2C_UNK *) ((s8 *) &gScreenStack + (screenStackDepth * 4))) = gScreen;
    gScreen                                                        = screen;
}

/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK gFades;
extern s32 gScreen;

/* Returns 1 if a fade is in progress on either screen. */
s32 Fade_IsAnyActive(void) {
    s32 var_r0;
    s32 var_r0_2;

    if (*((M2C_UNK *) ((s8 *) &gFades + (gScreen << 5))) != 0) {
        var_r0_2 = 1;
    } else {
        var_r0_2 = 0;
    }
    if (var_r0_2 != 0) {
        return var_r0_2;
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    if (*((M2C_UNK *) ((s8 *) &gFades + (gScreen << 5))) != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (gScreen == 0) {
        gScreen = 1;
        return var_r0;
    }
    gScreen = 0;
    return var_r0;
}

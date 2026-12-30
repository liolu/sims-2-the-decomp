#include "m2c.h"

extern M2C_UNK gFades;
extern s32 gScreen;

/* Returns 1 if a fade is in progress on the current screen (gFades, 0x20 bytes per screen). */
s32 Fade_IsActive(void) {
    if (*((M2C_UNK *) ((s8 *) &gFades + (gScreen << 5))) != 0) {
        return 1;
    }
    return 0;
}

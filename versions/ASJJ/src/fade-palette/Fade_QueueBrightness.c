#include "m2c.h"

extern s32 gScreen;
extern u8 *gPendingDisplay;

/* Stores the requested brightness of a screen in gPendingDisplay and raises a flag; it is applied at the next
 * VBlank. */
void Fade_QueueBrightness(s32 brightness) {
    u8 *ip;

    ip = (u8 *) (gScreen * 8) + (u32) gPendingDisplay;
    if (brightness == *(s32 *) (ip + 12)) {
        return;
    }
    *(s32 *) (ip + 12)                  = brightness;
    ip                                  = gPendingDisplay;
    *(s32 *) (ip + (gScreen << 3) + 16) = 1;
}

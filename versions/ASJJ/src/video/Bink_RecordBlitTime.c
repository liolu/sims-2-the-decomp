/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Adds to the total +0x29C the time elapsed since the frame blit started (+0x264), then resets that start. */
void Bink_RecordBlitTime(void *bink, s32 now) {
    s32 blitStart;

    blitStart = M2C_FIELD(bink, s32 *, 0x264);
    if (blitStart == 0) {
        return;
    }
    M2C_FIELD(bink, s32 *, 0x29C) = (s32) (M2C_FIELD(bink, s32 *, 0x29C) + (now - blitStart));
    M2C_FIELD(bink, s32 *, 0x264) = 0;
}

/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Measures the duration of the frame that ends and keeps the two slowest frames of the video (+0x278 to +0x284). */
extern "C" void Bink_RecordFrameTime(u8 *bink, s32 now) {
    s32 duration;
    s32 slowest;

    duration = *(s32 *) (bink + 0x274);
    if (duration == 0) {
        return;
    }
    *(s32 *) (bink + 0x274) = 0;
    duration                = now - duration;
    slowest                 = *(s32 *) (bink + 0x278);
    if ((u32) duration > (u32) slowest) {
        *(s32 *) (bink + 0x280) = slowest;
        *(s32 *) (bink + 0x284) = *(s32 *) (bink + 0x27C);
        *(s32 *) (bink + 0x278) = duration;
        *(s32 *) (bink + 0x27C) = *(s32 *) (bink + 0xC);
        return;
    }
    if ((u32) duration > *(u32 *) (bink + 0x280)) {
        *(s32 *) (bink + 0x280) = duration;
        *(s32 *) (bink + 0x284) = *(s32 *) (bink + 0xC);
    }
}

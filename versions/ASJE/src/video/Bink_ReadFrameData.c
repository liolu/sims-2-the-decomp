/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

s32 RADTimerRead();
M2C_UNK Bink_ServiceSound(void *);

/* Makes frame frameNo current and loads its compressed data from memory or file, then updates the frame number
 * (+0xC). */
void Bink_ReadFrameData(u8 *bink, s32 frameNo) {
    s32 *offsets;
    s32 a, b, c;
    s32 now;
    s32 i;
    s32 j;

    *(s32 *) (bink + 0x2F8) = 0;
    i                       = frameNo;
    if (i != 0) {
        i -= 1;
    }
    if (*(s32 *) (bink + 0x2E8) != 0) {
        Bink_ServiceSound(bink);
    }
    *(s32 *) (bink + 0x10) = *(s32 *) (bink + 0xC);
    if (i == 0) {
        now = RADTimerRead();
        if (*(s32 *) (bink + 0x2D8) == 0) {
            *(s32 *) (bink + 0x2D8) = now;
        }
        if ((u32) (now - *(s32 *) (bink + 0x2D8)) > 0x493E0U) {
            *(s32 *) (bink + 0x2D8) = now;
            *(s32 *) (bink + 0x2DC) = 1;
        }
    }
    a = *(s32 *) (bink + 0xE8);
    if (a != 0) {
        offsets                = *(s32 **) (bink + 0xEC);
        b                      = offsets[i] & ~1;
        c                      = *offsets & ~1;
        *(s32 *) (bink + 0xE4) = a + (b - c);
    } else {
        offsets = *(s32 **) (bink + 0xEC);
        j       = i + 1;
        b       = offsets[i] & ~1;
        c       = offsets[j] & ~1;
        (*(void (**)(u8 *, s32, s32, s32, s32))(bink + 0xF4))(bink + 0xF0, i, b, *(s32 *) (bink + 0xE4), c - b);
    }
    if (*(s32 *) (bink + 0x2E8) != 0) {
        Bink_ServiceSound(bink);
    }
    *(s32 *) (bink + 0xC) = i + 1;
}

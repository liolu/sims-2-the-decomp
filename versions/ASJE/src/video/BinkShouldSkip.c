/* compiler: 1.2/sp3 */
#include "m2c.h"

s32 RADTimerRead();
u32 mult64andshift(s32, s32, M2C_UNK);
s32 mult64anddiv(s32, s32, s32);

/* Returns 1 if the video is more than two frames late and display should be skipped (the game then avoids the
 * copy), else 0. */
s32 BinkShouldSkip(void *bink) {
    u32 elapsed;
    u32 allowedTime;

    allowedTime = mult64andshift(mult64anddiv((M2C_FIELD(bink, s32 *, 0x258) - M2C_FIELD(bink, s32 *, 0x26C)) * 0x3E8,
                                              M2C_FIELD(bink, s32 *, 0x18), M2C_FIELD(bink, s32 *, 0x14)),
                                 M2C_FIELD(M2C_FIELD(bink, void **, 0x2F0), s32 *, 0x6C), 0x10);
    elapsed     = RADTimerRead() - (M2C_FIELD(bink, s32 *, 0x268) + M2C_FIELD(bink, s32 *, 0x328));
    if ((elapsed >= allowedTime) && ((u32) (elapsed - allowedTime) > (u32) M2C_FIELD(bink, u32 *, 0x270))) {
        return 1;
    }
    return 0;
}

/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct One {
    s32 v;
};
extern "C" void CActorSprite_SetScale(void *, One, One, s32);

/* Turns the energy needle toward its target angle, by at most 0x80 per frame, on its two icons (+0x2C and +0x3C). */
extern "C" void MetalDetector_UpdateNeedle(MetalDetector *display) {
    s32 scratch[19];
    s32 delta;
    s64 p;
    s32 ang;
    u8 *sprite;
    s32 z;
    s32 h;
    s32 v;
    s32 k;

    v           = display->needleAngle;
    scratch[11] = v;
    delta       = display->needleTarget - v;
    scratch[0]  = delta;
    scratch[1]  = 0;
    scratch[12] = 0;
    if (delta > scratch[1]) {
        scratch[2]  = 0x80;
        scratch[13] = 0x80;
        if (delta > scratch[2]) {
            scratch[3]  = 0x80;
            scratch[14] = 0x80;
            scratch[0]  = 0x80;
            goto join;
        }
    }
    delta       = scratch[0];
    scratch[4]  = 0;
    scratch[15] = 0;
    if (delta < scratch[4]) {
        scratch[5]  = -0x80;
        scratch[16] = -0x80;
        if (delta < scratch[5]) {
            scratch[6]  = -0x80;
            scratch[17] = -0x80;
            scratch[0]  = -0x80;
        }
    }
join:
    delta                = scratch[0];
    scratch[18]          = delta;
    display->needleAngle = display->needleAngle + delta;
    k                    = 0x1000;
    scratch[8]           = k;
    scratch[7]           = k;
    CActorSprite_SetScale(
        display->unk_2C, *(One *) (s32 *) &scratch[7], *(One *) (s32 *) &scratch[8],
        (s16) (((u32) ((((s64) * (s32 *) &display->needleAngle * 0x28be60db9391LL) + 0x80000000000LL) >> 32) << 4) >> 16));
    k           = 0x1000;
    scratch[10] = k;
    scratch[9]  = k;
    CActorSprite_SetScale(
        display->unk_3C, *(One *) (s32 *) &scratch[9], *(One *) (s32 *) &scratch[10],
        (s16) (((u32) ((((s64) * (s32 *) &display->needleAngle * 0x28be60db9391LL) + 0x80000000000LL) >> 32) << 4) >> 16));
    sprite                   = (u8 *) display->unk_2C;
    *(s32 *) (sprite + 0x10) = (*(s32 *) (sprite + 0x10) & ~0x300) | 0x300;
    sprite                   = (u8 *) display->unk_3C;
    *(s32 *) (sprite + 0x10) = (*(s32 *) (sprite + 0x10) & ~0x300) | 0x300;
}

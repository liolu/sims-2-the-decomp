/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Func020dc854Sub {
    u8 unk_00[0x6C];
    s32 unk_6C;
} Func020dc854Sub;

typedef struct Func020dc854Obj {
    u8 unk_000[0x14];
    s32 unk_014;
    s32 unk_018;
    u8 unk_01C[0x23C];
    s32 unk_258;
    u8 unk_25C[0xC];
    s32 unk_268;
    s32 unk_26C;
    u32 unk_270;
    u8 unk_274[0x7C];
    Func020dc854Sub *unk_2F0;
    u8 unk_2F4[0x34];
    s32 unk_328;
} Func020dc854Obj;

s32 RADTimerRead();
u32 mult64andshift(s32, s32, M2C_UNK);
s32 mult64anddiv(s32, s32, s32);

/* Returns 1 if the video is more than two frames late and display should be skipped (the game then avoids the
 * copy), else 0. */
s32 BinkShouldSkip(void *bink) {
    Func020dc854Obj *obj = bink;
    u32 elapsed;
    u32 allowedTime;

    allowedTime = mult64andshift(mult64anddiv((obj->unk_258 - obj->unk_26C) * 0x3E8, obj->unk_018, obj->unk_014),
                                 obj->unk_2F0->unk_6C, 0x10);
    elapsed     = RADTimerRead() - (obj->unk_268 + obj->unk_328);
    if ((elapsed >= allowedTime) && ((u32) (elapsed - allowedTime) > obj->unk_270)) {
        return 1;
    }
    return 0;
}

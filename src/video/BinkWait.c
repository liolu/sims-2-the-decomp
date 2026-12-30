/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

void Bink_StartSyncTimer(void *);
void Bink_ServiceSound(void *);
s32 RADTimerRead(void);
void Bink_RecordBlitTime(void *, s32);
void Bink_RecordFrameTime(void *, s32);
u32 mult64anddiv(s32, s32, s32);
s32 mult64andshift(u32, s32, s32);

typedef struct Func020dc404Sub {
    u8 unk_00[0x6C];
    s32 unk_6C;
} Func020dc404Sub;

typedef struct Func020dc404Obj {
    u8 unk_000[0x14];
    s32 unk_014;
    s32 unk_018;
    s32 unk_01C;
    u32 unk_020;
    u8 unk_024[0xB0];
    u32 unk_0D4;
    u8 unk_0D8[4];
    s32 unk_0DC;
    u8 unk_0E0[8];
    s32 unk_0E8;
    u8 unk_0EC[4];
    u8 unk_0F0[0x10];
    void (*unk_100)(void *);
    u8 unk_104[0x34];
    union {
        u32 u;
        s32 s;
    } unk_138;
    u32 unk_13C;
    u8 unk_140[0x118];
    s32 unk_258;
    u8 unk_25C[0xC];
    s32 unk_268;
    s32 unk_26C;
    s32 unk_270;
    u8 unk_274[0x14];
    s32 unk_288;
    u8 unk_28C[0x5C];
    s32 unk_2E8;
    u8 unk_2EC[4];
    Func020dc404Sub *unk_2F0;
    u8 unk_2F4[0x34];
    s32 unk_328;
    u32 unk_32C;
    s32 unk_330;
} Func020dc404Obj;

/* Tells whether to keep waiting before the next frame: returns 1 to wait, 0 when it is time to decode; while
 * waiting it reads the file ahead. */
s32 BinkWait(void *bink) {
    Func020dc404Obj *video;
    s32 now;
    s32 startTime;
    s32 dueTime;
    s32 elapsed;
    s32 lateness;
    s32 delay;
    u32 catchUp;
    u32 bufferLimit;

    video = (Func020dc404Obj *) bink;
    if (bink == NULL) {
        return 0;
    }
    if ((video->unk_258 == 0 && video->unk_0DC == 0) || video->unk_01C != 0) {
        return 0;
    }
    startTime = video->unk_268;
    if (startTime == 0) {
        Bink_StartSyncTimer(bink);
        startTime = video->unk_268;
    }
    if (video->unk_2E8 != 0) {
        Bink_ServiceSound(bink);
    }
    now = RADTimerRead();
    Bink_RecordBlitTime(bink, now);
    Bink_RecordFrameTime(bink, now);
    if ((video->unk_0DC == 0) && ((video->unk_2E8 == 0) || (video->unk_288 != 0))) {
        if (video->unk_014 == 0) {
            return 0;
        }
        dueTime = mult64andshift(mult64anddiv((video->unk_258 - video->unk_26C) * 1000, video->unk_018, video->unk_014),
                                 video->unk_2F0->unk_6C, 0x10);
        elapsed = now - (startTime + video->unk_328);
        if (elapsed >= dueTime) {
            lateness = elapsed - dueTime;
            if (lateness > video->unk_270) {
                if (video->unk_2E8 == 0) {
                    video->unk_268 = now;
                    video->unk_26C = video->unk_258 - 1;
                    video->unk_330 = 0;
                } else {
                    video->unk_328 = lateness;
                    video->unk_32C = mult64anddiv(video->unk_328, video->unk_018, video->unk_014);
                }
            }
            catchUp = video->unk_32C;
            delay   = video->unk_328;
            if ((u32) delay < catchUp) {
                video->unk_328 = 0;
            } else {
                video->unk_328 = delay - catchUp;
            }
            return 0;
        }
    }
    if (video->unk_0E8 == 0) {
        if ((video->unk_020 & 0x08000000) != 0 ||
            (bufferLimit = video->unk_0D4, bufferLimit = (bufferLimit < video->unk_138.u) ? bufferLimit : video->unk_138.s,
             video->unk_13C < (bufferLimit >> 1))) {
            video->unk_100(video->unk_0F0);
        }
    }
    return 1;
}

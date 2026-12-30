/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

void Bink_StartSyncTimer(void *);
void Bink_ServiceSound(void *);
s32 RADTimerRead(void);
void Bink_RecordBlitTime(void *, s32);
void Bink_RecordFrameTime(void *, s32);
u32 mult64anddiv(s32, s32, s32);
s32 mult64andshift(u32, s32, s32);

/* Tells whether to keep waiting before the next frame: returns 1 to wait, 0 when it is time to decode; while
 * waiting it reads the file ahead. */
s32 BinkWait(void *bink) {
    u8 *video;
    s32 now;
    s32 startTime;
    s32 dueTime;
    s32 elapsed;
    s32 lateness;
    s32 delay;
    u32 catchUp;
    u32 bufferLimit;

    video = (u8 *) bink;
    if (bink == NULL) {
        return 0;
    }
    if ((*(s32 *) (video + 0x258) == 0 && *(s32 *) (video + 0xDC) == 0) || *(s32 *) (video + 0x1C) != 0) {
        return 0;
    }
    startTime = *(s32 *) (video + 0x268);
    if (startTime == 0) {
        Bink_StartSyncTimer(bink);
        startTime = *(s32 *) (video + 0x268);
    }
    if (*(s32 *) (video + 0x2E8) != 0) {
        Bink_ServiceSound(bink);
    }
    now = RADTimerRead();
    Bink_RecordBlitTime(bink, now);
    Bink_RecordFrameTime(bink, now);
    if ((*(s32 *) (video + 0xDC) == 0) && ((*(s32 *) (video + 0x2E8) == 0) || (*(s32 *) (video + 0x288) != 0))) {
        if (*(s32 *) (video + 0x14) == 0) {
            return 0;
        }
        dueTime = mult64andshift(mult64anddiv((*(s32 *) (video + 0x258) - *(s32 *) (video + 0x26C)) * 1000,
                                              *(s32 *) (video + 0x18), *(s32 *) (video + 0x14)),
                                 *(s32 *) ((u8 *) *(void **) (video + 0x2F0) + 0x6C), 0x10);
        elapsed = now - (startTime + *(s32 *) (video + 0x328));
        if (elapsed >= dueTime) {
            lateness = elapsed - dueTime;
            if (lateness > *(s32 *) (video + 0x270)) {
                if (*(s32 *) (video + 0x2E8) == 0) {
                    *(s32 *) (video + 0x268) = now;
                    *(s32 *) (video + 0x26C) = *(s32 *) (video + 0x258) - 1;
                    *(s32 *) (video + 0x330) = 0;
                } else {
                    *(s32 *) (video + 0x328) = lateness;
                    *(u32 *) (video + 0x32C) =
                        mult64anddiv(*(s32 *) (video + 0x328), *(s32 *) (video + 0x18), *(s32 *) (video + 0x14));
                }
            }
            catchUp = *(u32 *) (video + 0x32C);
            delay   = *(s32 *) (video + 0x328);
            if ((u32) delay < catchUp) {
                *(s32 *) (video + 0x328) = 0;
            } else {
                *(s32 *) (video + 0x328) = delay - catchUp;
            }
            return 0;
        }
    }
    if (*(s32 *) (video + 0xE8) == 0) {
        if ((*(u32 *) (video + 0x20) & 0x08000000) != 0 ||
            (bufferLimit = *(u32 *) (video + 0xD4),
             bufferLimit = (bufferLimit < *(u32 *) (video + 0x138)) ? bufferLimit : *(volatile u32 *) (video + 0x138),
             *(u32 *) (video + 0x13C) < (bufferLimit >> 1))) {
            (*(void (**)(void *))(video + 0x100))(video + 0xF0);
        }
    }
    return 1;
}

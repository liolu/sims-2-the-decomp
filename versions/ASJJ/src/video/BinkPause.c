/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

s32 RADTimerRead();
void Bink_RecordBlitTime(void *, s32);
void Bink_RecordFrameTime(void *, s32);
void Bink_ServiceSound(void *);

/* Pauses (pauseArg = 1) or resumes (0) a Bink video with all its tracks and corrects the elapsed time. Returns the
 * pause state (+0xDC). */
s32 BinkPause(u8 *binkArg, s32 pauseArg) {
    u32 trackIndex;
    s32 wasPaused;
    s32 now;
    s32 trackOffset;
    s32 arg1;
    u8 *bink;
    u32 trackCount;
    s32 v;
    u8 *track;
    void (*fp)(void *, s32);

    bink      = binkArg;
    arg1      = pauseArg;
    wasPaused = 0;
    if (bink == 0) {
        return wasPaused;
    }
    now = RADTimerRead();
    Bink_RecordBlitTime(bink, now);
    Bink_RecordFrameTime(bink, now);
    if (arg1 == 0) {
        if (*(s32 *) (bink + 0xdc) != 0) {
            wasPaused = 1;
        }
    } else if (*(s32 *) (bink + 0xdc) == 0) {
        v = *(s32 *) (bink + 0x268);
        if (v != 0) {
            *(s32 *) (bink + 0x330) = now - v;
        } else {
            *(s32 *) (bink + 0x330) = wasPaused;
        }
    }
    *(s32 *) (bink + 0xdc) = arg1;
    trackCount             = *(u32 *) (bink + 0x2e8);
    trackIndex             = 0;
    if (trackIndex < trackCount) {
        trackOffset = trackIndex;
        do {
            track = *(u8 **) (bink + 0x2f0) + trackOffset;
            fp    = *(void (**)(void *, s32))(track + 0x14);
            fp(track, arg1);
            trackCount = *(u32 *) (bink + 0x2e8);
            trackIndex += 1;
            trackOffset += 0x17c;
        } while (trackIndex < trackCount);
    }
    if (*(s32 *) (bink + 0x258) != 0 && trackCount != 0) {
        Bink_ServiceSound(bink);
    }
    if (wasPaused != 0) {
        v                       = RADTimerRead();
        *(s32 *) (bink + 0x268) = v - *(s32 *) (bink + 0x330);
    }
    return *(s32 *) (bink + 0xdc);
}

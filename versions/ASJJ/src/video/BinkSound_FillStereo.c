/* compiler: 1.2/sp2p3 -nointerworking */
#include "classes.h"
#include "m2c.h"

extern M2C_UNK memset(void *, s32, u32);
extern M2C_UNK DC_FlushRange(void *, u32);

typedef struct {
    u8 unk_0[0x24];
    s32 cnt;
} SubS;

static inline void incr(SubS *x) {
    x->cnt = x->cnt + 1;
}

/* Fills the next quarter of a stereo track buffer, splitting left and right, or writes silence if the track is
 * offset, paused or out of data. */
void BinkSound_FillStereo(BinkSoundTrack *track) {
    u8 *leftDst;
    u8 *rightDst;
    u32 remaining;
    s32 sampleCount;
    s32 offset;
    u16 *src;
    u32 buffered;
    u32 halfBuffered;

    remaining = track->outSize;
    leftDst   = (u8 *) track->outBuffer;
    rightDst  = track->outBufferRight;
    if (track->firstFill == 0) {
        remaining = remaining >> 2;
        offset    = remaining * track->fillIndex;
        incr((SubS *) &track->volume);
        leftDst  = leftDst + offset;
        rightDst = rightDst + offset;
        if (track->fillIndex >= 4) {
            track->fillIndex = 0;
        }
    }
    if (track->enabled == 0) {
        goto flush;
    }
    if (track->paused != 1) {
        goto loop;
    }
flush:
    memset(leftDst, 0, remaining);
    memset(rightDst, 0, remaining);
    DC_FlushRange(leftDst, remaining);
    DC_FlushRange(rightDst, remaining);
    return;
loop:
    if ((u16 *) track->readPtr == (u16 *) track->bufferEnd) {
        *(u16 **) (((u8 *) track) + 0x38) = *(u16 **) (((u8 *) track) + 0x2C);
    }
    src         = (u16 *) track->readPtr;
    buffered    = track->bufferedBytes;
    sampleCount = (s32) (track->bufferEnd - (s32) src) >> 1;
    if ((u32) sampleCount > remaining) {
        sampleCount = (s32) remaining;
    }
    halfBuffered = buffered >> 1;
    if ((u32) sampleCount > halfBuffered) {
        if (buffered == 0) {
            track->underrun = 1;
            goto flush;
        }
        sampleCount = (s32) halfBuffered;
    }
    if ((s32) track->bits == 8) {
        u8 *end = leftDst + sampleCount;
        u8 *a   = leftDst;
        u8 *b   = rightDst;
        do {
            u16 sample = *src;
            src += 1;
            *a = (u8) (sample >> 8);
            a += 1;
            *b = (u8) sample;
            b += 1;
        } while (a < end);
    } else {
        u8 *end = leftDst + sampleCount;
        u8 *a   = leftDst;
        u8 *b   = rightDst;
        do {
            u32 sample = *(u32 *) src;
            src += 2;
            *(u16 *) a = (u16) (sample >> 16);
            a += 2;
            *(u16 *) b = (u16) sample;
            b += 2;
        } while (a < end);
    }
    track->bufferedBytes              = track->bufferedBytes - (sampleCount * 2);
    *(u16 **) (((u8 *) track) + 0x38) = *(u16 **) (((u8 *) track) + 0x38) + sampleCount;
    DC_FlushRange(leftDst, (u32) sampleCount);
    DC_FlushRange(rightDst, (u32) sampleCount);
    leftDst   = leftDst + sampleCount;
    rightDst  = rightDst + sampleCount;
    remaining = remaining - sampleCount;
    if (remaining == 0) {
        track->firstFill = 0;
        return;
    }
    goto loop;
}

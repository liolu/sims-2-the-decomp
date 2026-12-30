/* compiler: 1.2/sp2p3 -nointerworking */
#include "classes.h"
#include "m2c.h"

void DC_FlushRange(s32, u32);
void memset(s32, s32, u32);
void __copy_mem(s32, s32, u32);

/* Fills the next quarter of a mono track buffer by plain copy, or writes silence if the track is off, paused or
 * out of data. */
void BinkSound_FillMono(BinkSoundTrack *track) {
    s32 dst;
    u32 remaining;
    u32 chunkSize;
    u32 readPos;
    s32 fillSlot;

    remaining = track->outSize;
    dst       = track->outBuffer;
    if (track->firstFill == 0) {
        volatile u8 *p;
        s32 t;
        fillSlot                     = track->fillIndex;
        p                            = (u8 *) &track->volume;
        t                            = *(volatile s32 *) (p + 0x24);
        remaining                    = remaining >> 2;
        *(volatile s32 *) (p + 0x24) = t + 1;
        dst += remaining * fillSlot;
        if (track->fillIndex >= 4) {
            track->fillIndex = 0;
        }
    }
    if (track->enabled == 0 || track->paused == 1) {
    zero:
        memset(dst, 0, remaining);
        DC_FlushRange(dst, remaining);
        return;
    }
    do {
        if ((s32) track->readPtr == track->bufferEnd) {
            track->readPtr = (s32) track->buffer;
        }
        readPos   = track->readPtr;
        chunkSize = (u32) track->bufferEnd - readPos;
        if (chunkSize > remaining) {
            chunkSize = remaining;
        }
        if (chunkSize > track->bufferedBytes) {
            if (track->bufferedBytes == 0) {
                track->underrun = 1;
                goto zero;
            }
            chunkSize = track->bufferedBytes;
        }
        __copy_mem(dst, readPos, chunkSize);
        track->bufferedBytes = track->bufferedBytes - chunkSize;
        track->readPtr       = (s32) track->readPtr + chunkSize;
        DC_FlushRange(dst, chunkSize);
        dst += chunkSize;
        remaining -= chunkSize;
    } while (remaining != 0);
    track->firstFill = 0;
}

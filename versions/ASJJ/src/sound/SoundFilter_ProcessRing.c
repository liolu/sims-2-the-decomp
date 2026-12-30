/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Mem_Set(u8 *a, s32 b, s32 c);
void Mem_Copy(u8 *a, u8 *b, u32 c);
void Sound_FirFilter16Entry(u8 *a, u8 *b, u32 c, u8 *d, u8 *e);
void Sound_FirFilter8Entry(u8 *a, u8 *b, u32 c, u8 *d, u8 *e);
void SoundFilter_BiquadS16(u8 *a, u8 *b, u32 c, u8 *d, u8 *e);
void SoundFilter_BiquadS8(u8 *a, u8 *b, u32 c, u8 *d, u8 *e);

typedef struct {
    u8 *data;
    u32 pos;
    u32 size;
    s16 buf[16];
    u8 mode;
} Ring;

/* Filters sampleCount samples of the circular buffer ring with filter filter, in 8 or 16 bits, keeping the history
 * for the next pass when the buffer wraps. */
void SoundFilter_ProcessRing(u8 *filter, Ring *ring, u32 sampleCount) {
    // DECL-BEGIN
    u32 firstCount;
    u32 i;
    u32 c;
    u32 historyLen;
    u32 size;
    u32 st;
    s32 sampleBytes;
    u32 k;
    u32 pos;
    u8 *t7;
    // DECL-END
    u8 *src;
    u32 wrapCount;
    s32 history[8];
    u8 *buf = (u8 *) &history[0];

    sampleBytes = (ring->mode == 1) ? 2 : 1;
    Mem_Set(buf, 0, 0x20);
    if (filter[0] < 2) {
        historyLen = 0x10;
    } else if (filter[0] < 7) {
        historyLen = 3;
    }
    pos  = ring->pos;
    src  = ring->data + pos * sampleBytes;
    size = ring->size;
    if (pos + sampleCount >= size) {
        firstCount = size - pos;
        ring->pos  = 0;
        wrapCount  = sampleCount - firstCount;
    } else {
        ring->pos  = pos + sampleCount;
        firstCount = sampleCount;
        wrapCount  = 0;
    }
    if (sampleCount < historyLen) {
        if (ring->mode == 1) {
            s16 *p = (s16 *) history;
            c      = historyLen - sampleCount;
            i      = 0;
            if (c != 0) {
                do {
                    *p++ = ring->buf[sampleCount + i];
                    i++;
                } while (i < c);
            }
            t7  = (u8 *) p;
            st  = (ring->mode == 1) ? 2 : 1;
            pos = ring->pos;
            if (pos == 0) {
                Mem_Copy(t7, ring->data + st * (ring->size - sampleCount), sampleCount * st);
            } else if (pos < sampleCount) {
                Mem_Copy(t7, ring->data + st * (ring->size + pos - sampleCount), st * (sampleCount - pos));
                k = ring->pos;
                Mem_Copy(t7 + st * (sampleCount - k), ring->data, k * st);
            } else {
                Mem_Copy(t7, ring->data + st * (pos - sampleCount), sampleCount * st);
            }
        } else {
            s8 *p = (s8 *) history;
            c     = historyLen - sampleCount;
            i     = 0;
            if (c != 0) {
                u8 *q = (u8 *) ring + sampleCount;
                do {
                    *p++ = ((s8 *) (q + i))[12];
                    i++;
                } while (i < c);
            }
            t7  = (u8 *) p;
            st  = (ring->mode == 1) ? 2 : 1;
            pos = ring->pos;
            if (pos == 0) {
                Mem_Copy(t7, ring->data + st * (ring->size - sampleCount), sampleCount * st);
            } else if (pos < sampleCount) {
                Mem_Copy(t7, ring->data + st * (ring->size + pos - sampleCount), st * (sampleCount - pos));
                k = ring->pos;
                Mem_Copy(t7 + st * (sampleCount - k), ring->data, k * st);
            } else {
                Mem_Copy(t7, ring->data + st * (pos - sampleCount), sampleCount * st);
            }
        }
    } else {
        st  = (ring->mode == 1) ? 2 : 1;
        pos = ring->pos;
        if (pos == 0) {
            Mem_Copy(buf, ring->data + st * (ring->size - historyLen), historyLen * st);
        } else if (pos < historyLen) {
            Mem_Copy(buf, ring->data + st * (ring->size + pos - historyLen), st * (historyLen - pos));
            k = ring->pos;
            Mem_Copy((u8 *) history + st * (historyLen - k), ring->data, k * st);
        } else {
            Mem_Copy(buf, ring->data + st * (pos - historyLen), historyLen * st);
        }
    }
    if (filter[0] < 2) {
        if (ring->mode == 1) {
            Sound_FirFilter16Entry(src, src, firstCount, filter + 0xc, (u8 *) ring->buf);
        } else {
            Sound_FirFilter8Entry(src, src, firstCount, filter + 0xc, (u8 *) ring->buf);
        }
    } else {
        if (ring->mode == 1) {
            SoundFilter_BiquadS16(src, src, firstCount, filter + 0xc, (u8 *) ring->buf);
        } else {
            SoundFilter_BiquadS8(src, src, firstCount, filter + 0xc, (u8 *) ring->buf);
        }
    }
    Mem_Copy((u8 *) ring->buf, buf, historyLen * sampleBytes);
    if (filter[0] >= 3 && filter[0] < 7) {
        u8 *d;
        st  = (ring->mode == 1) ? 2 : 1;
        pos = ring->pos;
        if (pos == 0) {
            Mem_Copy((u8 *) ring->buf + 3 * sampleBytes, ring->data + st * (ring->size - 2), st * 2);
        } else if (pos < 2) {
            d = (u8 *) ring->buf + 3 * sampleBytes;
            Mem_Copy(d, ring->data + st * (ring->size + pos - 2), st * (2 - pos));
            k = ring->pos;
            Mem_Copy(d + st * (2 - k), ring->data, k * st);
        } else {
            Mem_Copy((u8 *) ring->buf + 3 * sampleBytes, ring->data + st * (pos - 2), st * 2);
        }
    }
    if (wrapCount != 0) {
        SoundFilter_ProcessRing(filter, ring, wrapCount);
    }
}

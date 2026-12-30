/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct BitStreamView {
    u32 bits;
    u32 *p;
    u32 avail;
    u32 *start;
} BitStreamView;

extern s32 *data_02142f70;
extern s32 data_0213875c[];

s32 *radmalloc(s32 size);
s32 BinkAudio_UnpackFloat(s32 v);
s32 _fmul(s32 a, s32 b);
s32 _ffix(s32 a);
void BinkAudio_ReadCoefs(s32 *obj, u32 n, BitStreamView *bs, s32 *tbl, u32 *bounds);
void fftsg_ddct(s32 n, s32 dir, s32 *buf, s32 a, s32 b);
void fftsg_rdft(s32 n, s32 dir, s32 *buf, s32 a, s32 b);
void BinkAudio_ConvertToS16(s32 dst, s32 *buf, s32 a, s32 n);
void BinkAudio_InterleaveToS16(s32 dst, s32 *buf, s32 a, s32 n);

/* Decompresses and dequantises the coefficients of an audio block, applies the inverse DCT or FFT and outputs
 * 16-bit PCM. Returns the bytes read. */
u32 BinkAudio_DecodeTransform(s32 blockLen, s32 gain, u32 channelCount, u32 flags, s32 a4, s32 a5, s32 output, u32 *src,
                              u32 bandCount, u32 *bandLimits) {
    BitStreamView bs;
    s32 tbl[26];
    s32 *coefs;
    u32 k;
    u32 i;
    u32 useDct;
    u32 v;
    u32 word;

    if (data_02142f70 == 0) {
        data_02142f70 = radmalloc(0x4000);
    }
    bs.start = src;
    bs.p     = src;
    bs.avail = 0;
    bs.bits  = 0;
    useDct   = flags & 1;
    if (useDct) {
        if (bs.avail >= 2) {
            bs.bits >>= 2;
            bs.avail -= 2;
        } else {
            word     = *bs.p;
            bs.bits  = word >> (2 - bs.avail);
            bs.avail = bs.avail + 32 - 2;
            bs.p++;
        }
    }
    coefs = data_02142f70;
    for (k = 0; k < channelCount; k++) {
        if (bs.avail < 29) {
            word     = *bs.p;
            v        = (bs.bits | (word << bs.avail)) & 0x1FFFFFFF;
            bs.bits  = word >> (29 - bs.avail);
            bs.avail = bs.avail + 32 - 29;
            bs.p++;
        } else {
            bs.avail -= 29;
            v = bs.bits & 0x1FFFFFFF;
            bs.bits >>= 29;
        }
        coefs[0] = _ffix(_fmul(0x44800000, BinkAudio_UnpackFloat(v)));
        if (bs.avail < 29) {
            word     = *bs.p;
            v        = (bs.bits | (word << bs.avail)) & 0x1FFFFFFF;
            bs.bits  = word >> (29 - bs.avail);
            bs.avail = bs.avail + 32 - 29;
            bs.p++;
        } else {
            bs.avail -= 29;
            v = bs.bits & 0x1FFFFFFF;
            bs.bits >>= 29;
        }
        coefs[1] = _ffix(_fmul(0x44800000, BinkAudio_UnpackFloat(v)));
        for (i = 0; i < bandCount; i++) {
            if (bs.avail < 8) {
                word     = *bs.p;
                v        = (bs.bits | (word << bs.avail)) & 0xFF;
                bs.bits  = word >> (8 - bs.avail);
                bs.avail = bs.avail + 32 - 8;
                bs.p++;
            } else {
                bs.avail -= 8;
                v = bs.bits & 0xFF;
                bs.bits >>= 8;
            }
            tbl[i] = data_0213875c[v > 95 ? 95 : v];
        }
        BinkAudio_ReadCoefs(coefs, blockLen, &bs, tbl, bandLimits);
        if (useDct) {
            fftsg_ddct(blockLen, 1, coefs, a4, a5);
        } else {
            fftsg_rdft(blockLen, -1, coefs, a4, a5);
        }
        coefs += blockLen;
    }
    if (channelCount == 1) {
        BinkAudio_ConvertToS16(output, data_02142f70, gain, blockLen);
    } else {
        BinkAudio_InterleaveToS16(output, data_02142f70, gain, blockLen);
    }
    bs.avail = 0;
    return (u32) (((u8 *) bs.p - (u8 *) bs.start) * 8 - bs.avail) >> 3;
}

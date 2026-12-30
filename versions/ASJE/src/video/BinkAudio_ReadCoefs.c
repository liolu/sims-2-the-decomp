/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct BitStreamView {
    u32 bits;
    u32 *p;
    u32 avail;
} BitStreamView;

extern u8 data_02138688[];

void *memset(void *dst, s32 c, u32 n);

/* Reads the coefficients of an audio block from the bit stream, in groups of equal width, and multiplies them by
 * the quantiser of their band. */
void BinkAudio_ReadCoefs(u8 *coefs, u32 blockLen, BitStreamView *bs, s32 *quants, u32 *bandLimits) {
    u32 band;
    s32 *out;
    s32 quant;
    u32 *p;
    u32 bits;
    u32 avail;
    s32 negQuant;
    u32 i;
    u32 zeroCount;
    u32 runEnd;
    u32 v;
    u32 code;
    u32 bitWidth;
    u32 t;

    quant    = 0;
    negQuant = 0;
    band     = 0;
    p        = bs->p;
    bits     = bs->bits;
    avail    = bs->avail;
    while (bandLimits[band] * 2 < 2) {
        quant = quants[band];
        band++;
        negQuant = -quant;
    }
    out = (s32 *) (coefs + 8);
    i   = 2;
    while (i < blockLen) {
        if (avail == 0) {
            v     = *p++;
            avail = 31;
            bits  = v >> 1;
        } else {
            v = bits;
            bits >>= 1;
            avail--;
        }
        if (v & 1) {
            if (avail >= 4) {
                code = bits & 0xF;
                bits >>= 4;
                avail -= 4;
            } else {
                t     = *p;
                code  = (bits | (t << avail)) & 0xF;
                bits  = t >> (4 - avail);
                avail = avail + 32 - 4;
                p++;
            }
            runEnd = i + data_02138688[code] * 8;
        } else {
            runEnd = i + 8;
        }
        if (runEnd > blockLen) {
            runEnd = blockLen;
        }
        if (avail >= 4) {
            bitWidth = bits & 0xF;
            bits >>= 4;
            avail -= 4;
        } else {
            t        = *p;
            bitWidth = (bits | (t << avail)) & 0xF;
            bits     = t >> (4 - avail);
            avail    = avail + 32 - 4;
            p++;
        }
        if (bitWidth == 0) {
            zeroCount = runEnd - i;
            memset(out, 0, zeroCount << 2);
            out += zeroCount;
            i = runEnd;
            while (i > bandLimits[band] * 2) {
                quant = quants[band];
                band++;
                negQuant = -quant;
            }
        } else if (i < runEnd) {
            do {
                if (i == bandLimits[band] * 2) {
                    quant = quants[band];
                    band++;
                    negQuant = -quant;
                }
                if (avail < bitWidth) {
                    t     = *p;
                    code  = (bits | (t << avail)) & (0xFFFFFFFF >> (32 - bitWidth));
                    bits  = t >> (bitWidth - avail);
                    avail = avail + 32 - bitWidth;
                    p++;
                } else {
                    code = bits & (0xFFFFFFFF >> (32 - bitWidth));
                    bits >>= bitWidth;
                    avail -= bitWidth;
                }
                if (code != 0) {
                    if (avail == 0) {
                        v     = *p++;
                        avail = 31;
                        bits  = v >> 1;
                    } else {
                        v = bits;
                        bits >>= 1;
                        avail--;
                    }
                    *out++ = (s32) (((s64) (s32) (code << 10) * (s64) ((v & 1) ? negQuant : quant)) >> 10);
                } else {
                    *out++ = 0;
                }
                i++;
            } while (i < runEnd);
        }
    }
    bs->p     = p;
    bs->bits  = bits;
    bs->avail = avail;
}

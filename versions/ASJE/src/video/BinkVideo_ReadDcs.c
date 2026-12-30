/* compiler: 1.2/sp3 -nointerworking */
#include "m2c.h"

typedef struct BitStreamView {
    u32 bits;
    u32 *p;
    u32 avail;
} BitStreamView;

typedef struct Dec {
    u16 *cur;
    u16 *end;
    u32 vbits;
    u32 sgn;
    u8 pad10[0x18];
    u32 cntbits;
    u16 *buf;
} Dec;

void radmemset16(void *dst, u16 v, u32 size);

/* Reads a run of DC coefficients of DCT blocks: a full first value, then deltas in groups of eight, signed or not. */
void BinkVideo_ReadDcs(Dec *bundle, BitStreamView *bs) {
    u32 count;
    u32 *p;
    u32 bits;
    u32 avail;
    u32 w;
    u32 deltaBits;
    u16 *out;
    u32 groupSize;
    u32 i;
    u32 delta;
    u32 v;
    u32 s;
    u32 mask;
    u32 firstBits;

    if (bundle->cur != bundle->end) {
        return;
    }
    bits  = bs->bits;
    p     = bs->p;
    avail = bs->avail;
    if (avail < bundle->cntbits) {
        w     = *p;
        count = (bits | (w << avail)) & (0xFFFFFFFF >> (32 - bundle->cntbits));
        bits  = w >> (bundle->cntbits - avail);
        avail = avail + 32 - bundle->cntbits;
        p++;
    } else {
        count = bits & (0xFFFFFFFF >> (32 - bundle->cntbits));
        bits >>= bundle->cntbits;
        avail -= bundle->cntbits;
    }
    if (count != 0) {
        out = bundle->buf;
        if (bundle->sgn != 0) {
            firstBits = bundle->vbits - 1;
            if (avail < firstBits) {
                w     = *p;
                v     = (bits | (w << avail)) & (0xFFFFFFFF >> (32 - firstBits));
                bits  = w >> (firstBits - avail);
                avail = avail + 32 - firstBits;
                p++;
            } else {
                v = bits & (0xFFFFFFFF >> (32 - firstBits));
                bits >>= firstBits;
                avail -= firstBits;
            }
            if (v != 0) {
                if (avail == 0) {
                    avail = 31;
                    w     = *p++;
                    s     = w;
                    bits  = w >> 1;
                } else {
                    s = bits;
                    bits >>= 1;
                    avail--;
                }
                if (s & 1) {
                    v = -v;
                }
            }
        } else {
            if (avail < bundle->vbits) {
                w     = *p;
                v     = (bits | (w << avail)) & (0xFFFFFFFF >> (32 - bundle->vbits));
                bits  = w >> (bundle->vbits - avail);
                avail = avail + 32 - bundle->vbits;
                p++;
            } else {
                v = bits & (0xFFFFFFFF >> (32 - bundle->vbits));
                bits >>= bundle->vbits;
                avail -= bundle->vbits;
            }
        }
        *out++      = v;
        bundle->cur = bundle->buf;
        bundle->end = bundle->buf + count;
        count--;
        if (count != 0) {
            do {
                groupSize = count > 8 ? 8 : count;
                if (avail < 4) {
                    w         = *p;
                    deltaBits = (bits | (w << avail)) & 0xF;
                    bits      = w >> (4 - avail);
                    avail     = avail + 32 - 4;
                    p++;
                } else {
                    deltaBits = bits & 0xF;
                    bits >>= 4;
                    avail -= 4;
                }
                if (deltaBits != 0) {
                    i = groupSize;
                    while (i--) {
                        if (avail >= deltaBits) {
                            delta = bits & (0xFFFFFFFF >> (32 - deltaBits));
                            bits >>= deltaBits;
                            avail -= deltaBits;
                        } else {
                            w     = *p;
                            delta = (0xFFFFFFFF >> (32 - deltaBits)) & (bits | (w << avail));
                            bits  = w >> (deltaBits - avail);
                            avail = avail + 32 - deltaBits;
                            p++;
                        }
                        if (delta != 0) {
                            if (avail == 0) {
                                avail = 31;
                                w     = *p++;
                                s     = w;
                                bits  = w >> 1;
                            } else {
                                s = bits;
                                bits >>= 1;
                                avail--;
                            }
                            if (s & 1) {
                                delta = -delta;
                            }
                        }
                        v += delta;
                        *out++ = v;
                    }
                } else {
                    radmemset16(out, (u16) v, groupSize << 1);
                    out += groupSize;
                }
                count -= groupSize;
            } while (count != 0);
        }
    } else {
        bundle->cur = bundle->buf + 2;
        bundle->end = bundle->buf;
    }
    bs->p     = p;
    bs->bits  = bits;
    bs->avail = avail;
}

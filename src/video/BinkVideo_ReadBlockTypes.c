/* compiler: 1.2/sp3 -nointerworking */
#include "m2c.h"

typedef struct BitStreamView {
    u32 bits;
    u32 *p;
    u32 avail;
} BitStreamView;

typedef struct Dec {
    u8 *cur;
    u8 *end;
    u8 pad8[8];
    u8 sym[16];
    u32 nbits;
    u8 *lut;
    u32 cntbits;
    u8 *buf;
} Dec;

void *memset(void *dst, s32 c, u32 n);
extern u8 data_021288f4[];

/* Reads a run of Huffman coded block types; codes 12 to 15 repeat the previous type several times. */
void BinkVideo_ReadBlockTypes(Dec *bundle, BitStreamView *bs) {
    u32 symbolBits;
    u32 *p;
    u32 bits;
    u32 avail;
    u32 w;
    u32 lastType;
    u8 *out;
    u8 *lut;
    u8 *sym;
    u32 entry;
    u32 len;
    u32 v;
    u8 s;
    u32 count;
    u32 fill;
    u32 mask;

    if (bundle->cur != bundle->end) {
        return;
    }
    bits  = bs->bits;
    avail = bs->avail;
    p     = bs->p;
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
        bundle->cur = bundle->buf;
        bundle->end = bundle->buf + count;
        if (avail == 0) {
            avail = 31;
            w     = *p++;
            v     = w;
            bits  = w >> 1;
        } else {
            avail--;
            v = bits;
            bits >>= 1;
        }
        if ((v & 1) == 0) {
            sym        = bundle->sym;
            symbolBits = bundle->nbits;
            out        = bundle->buf;
            lut        = bundle->lut;
            lastType   = 0;
            if (count != 0) {
                mask = 0xFFFFFFFF >> (32 - symbolBits);
                do {
                    if (avail >= symbolBits) {
                        entry = lut[bits & mask];
                        s     = sym[entry & 0xF];
                        bits >>= entry >> 4;
                        avail -= entry >> 4;
                    } else {
                        w     = *p;
                        entry = lut[mask & (bits | (w << avail))];
                        s     = sym[entry & 0xF];
                        len   = entry >> 4;
                        if (avail >= len) {
                            bits >>= len;
                            avail -= len;
                        } else {
                            bits  = w >> (len - avail);
                            avail = avail + 32 - len;
                            p++;
                        }
                    }
                    if (s >= 12) {
                        s    = data_021288f4[s - 12];
                        fill = lastType | (lastType << 8);
                        fill = fill | (fill << 16);
                        count -= s;
                        if (((u32) out & 3) != 0) {
                            do {
                                *out++ = fill;
                            } while (--s != 0);
                            while (s >= 4) {
                                *(u32 *) out = fill;
                                out += 4;
                                s -= 4;
                            }
                            while (s != 0) {
                                *out++ = fill;
                                s--;
                            }
                        } else {
                            do {
                                *(u32 *) out = fill;
                                out += 4;
                            } while ((s -= 4) != 0);
                        }
                    } else {
                        lastType = s;
                        *out++   = s;
                        count--;
                    }
                } while (count != 0);
            }
        } else {
            if (avail < 4) {
                w     = *p;
                v     = (bits | (w << avail)) & 0xF;
                bits  = w >> (4 - avail);
                avail = avail + 32 - 4;
                p++;
            } else {
                v = bits & 0xF;
                bits >>= 4;
                avail -= 4;
            }
            memset(bundle->buf, v, count);
        }
    } else {
        bundle->cur = bundle->buf + 4;
        bundle->end = bundle->buf;
    }
    bs->p     = p;
    bs->bits  = bits;
    bs->avail = avail;
}

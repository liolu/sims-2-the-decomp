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

/* Reads a run of 8-bit pattern lines, each made of two Huffman coded nibbles. */
void BinkVideo_ReadPatterns(Dec *bundle, BitStreamView *bs) {
    u32 count;
    u32 *p;
    u32 bits;
    u32 avail;
    u32 w;
    u32 symbolBits;
    u8 *out;
    u8 *lut;
    u8 *sym;
    u32 entry;
    u32 len;
    u8 lowNibble;
    u8 highNibble;
    u32 mask;

    if (bundle->cur != bundle->end) {
        return;
    }
    avail = bs->avail;
    bits  = bs->bits;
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
        sym         = bundle->sym;
        symbolBits  = bundle->nbits;
        out         = bundle->buf;
        mask        = 0xFFFFFFFF >> (32 - symbolBits);
        lut         = bundle->lut;
        do {
            count--;
            if (avail >= symbolBits) {
                entry     = lut[bits & mask];
                lowNibble = sym[entry & 0xF];
                bits >>= entry >> 4;
                avail -= entry >> 4;
            } else {
                w         = *p;
                entry     = lut[mask & (bits | (w << avail))];
                lowNibble = sym[entry & 0xF];
                len       = entry >> 4;
                if (avail >= len) {
                    bits >>= len;
                    avail -= len;
                } else {
                    bits  = w >> (len - avail);
                    avail = avail + 32 - len;
                    p++;
                }
            }
            if (avail >= symbolBits) {
                entry      = lut[bits & mask];
                highNibble = sym[entry & 0xF];
                bits >>= entry >> 4;
                avail -= entry >> 4;
            } else {
                w          = *p;
                entry      = lut[mask & (bits | (w << avail))];
                highNibble = sym[entry & 0xF];
                len        = entry >> 4;
                if (avail >= len) {
                    bits >>= len;
                    avail -= len;
                } else {
                    bits  = w >> (len - avail);
                    avail = avail + 32 - len;
                    p++;
                }
            }
            *out++ = lowNibble | (highNibble << 4);
        } while (count != 0);
    } else {
        bundle->cur = bundle->buf + 4;
        bundle->end = bundle->buf;
    }
    bs->p     = p;
    bs->bits  = bits;
    bs->avail = avail;
}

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

typedef struct Ctx {
    u8 sym[16][16];
    u32 nbits[16];
    u8 *lut[16];
    u32 state;
} Ctx;

void *memset(void *dst, s32 c, u32 n);

/* Reads a run of colors like the recent version, but converts each signed value by adding 0x80; used by old Bink
 * files (flag 0x8000). */
void BinkVideo_ReadColorsOld(Dec *bundle, BitStreamView *bs, Ctx *ctx) {
    s32 count;
    u32 *p;
    u32 bits;
    u32 avail;
    u32 context;
    u32 symbolBits;
    u8 *out;
    u8 *lut;
    u8 *sym;
    u32 entry;
    u32 len;
    u32 v;
    u32 w;
    u32 lowNibble;
    u32 mask;
    s32 signedValue;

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
        symbolBits  = bundle->nbits;
        out         = bundle->buf;
        lut         = bundle->lut;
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
        context = ctx->state;
        if (v & 1) {
            count = -20 - count;
        }
        sym  = bundle->sym;
        mask = 0xFFFFFFFF >> (32 - symbolBits);
        do {
            count--;
            if (avail >= ctx->nbits[context]) {
                entry   = ctx->lut[context][bits & (0xFFFFFFFF >> (32 - ctx->nbits[context]))];
                context = ctx->sym[context][entry & 0xF];
                bits >>= entry >> 4;
                avail -= entry >> 4;
            } else {
                w       = *p;
                entry   = ctx->lut[context][(bits | (w << avail)) & (0xFFFFFFFF >> (32 - ctx->nbits[context]))];
                context = ctx->sym[context][entry & 0xF];
                len     = entry >> 4;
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
            v = lowNibble | (context << 4);
            if (v & 0x80) {
                signedValue = -(s8) (v & 0x7F);
            } else {
                signedValue = v & 0x7F;
            }
            *out++ = signedValue + 0x80;
        } while (count > 0);
        if (count < -22) {
            memset(bundle->buf, bundle->buf[0], -(count + 21));
        }
        ctx->state = context;
    } else {
        bundle->cur = bundle->buf + 4;
        bundle->end = bundle->buf;
    }
    bs->p     = p;
    bs->bits  = bits;
    bs->avail = avail;
}

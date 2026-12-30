/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
} Buf;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    u32 cur;
    s32 f18;
    Buf buf[2];
} Dec;

u8 *BinkVideo_DecodePlane(s32 a, s32 b, s32 c, s32 d, s32 e, u8 *p, s32 a5, s32 p1, s32 p2, s32 k, s32 a6, u32 flags,
                          u32 *res);

/* Decodes all the planes of a Bink frame: alpha if present, luminance, then both chroma planes except in grayscale
 * mode. Returns the number of unchanged blocks. */
u32 BinkVideo_DecodeFrame(Dec *decoder, s32 p1, s32 p2, u8 *data, s32 a5, s32 a6, u32 flags, u32 flags2) {
    u32 prevIndex;
    u32 nextIndex;
    u32 curIndex;
    u32 skipped;
    u8 *planeData;

    prevIndex = decoder->cur;
    nextIndex = prevIndex ^ 1;
    if (decoder->buf[nextIndex].f00 != 0) {
        decoder->cur = nextIndex;
    }
    curIndex = decoder->cur;
    skipped  = 0;
    if (flags2 & 0x100000) {
        if (flags & 0x100000) {
            BinkVideo_DecodePlane(decoder->buf[curIndex].f24, decoder->buf[prevIndex].f24, decoder->f4, decoder->f8,
                                  decoder->buf[prevIndex].f28, data + 4, a5, p1, p2, 1, a6, flags, &skipped);
        }
        data += *(s32 *) data;
    }
    skipped = 0;
    if (!(flags & 0x8000)) {
        data += 4;
    }
    planeData = BinkVideo_DecodePlane(decoder->buf[curIndex].f00, decoder->buf[prevIndex].f00, decoder->f4, decoder->f8,
                                      decoder->buf[prevIndex].f04, data, a5, p1, p2, 1, a6, flags, &skipped);
    if (!(flags & 0x8000)) {
        planeData = data + ((s32 *) data)[-1] - 4;
    }
    skipped >>= 2;
    if (!(flags & 0x20000)) {
        planeData = BinkVideo_DecodePlane(decoder->buf[curIndex].f0c, decoder->buf[prevIndex].f0c, decoder->fc, decoder->f10,
                                          decoder->buf[prevIndex].f10, planeData, a5, p1, p2, 2, a6, flags, &skipped);
        skipped   = 0;
        BinkVideo_DecodePlane(decoder->buf[curIndex].f18, decoder->buf[prevIndex].f18, decoder->fc, decoder->f10,
                              decoder->buf[prevIndex].f1c, planeData, a5, p1, p2, 2, a6, flags, &skipped);
    }
    return skipped;
}

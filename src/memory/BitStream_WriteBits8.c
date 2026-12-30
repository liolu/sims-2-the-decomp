/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct BitStreamView {
    u32 pos;
    u32 size;
    u8 *buf;
} BitStreamView;

/* Writes the low count bits (8 at most) of value into the bit stream stream. */
void BitStream_WriteBits8(BitStreamView *stream, s32 value, s32 count) {
    u32 mask      = (1 << count) - 1;
    u32 pos       = stream->pos;
    u8 *buf       = stream->buf;
    u32 shift     = pos & 7;
    u8 *p         = buf + (pos >> 3);
    u8 lo         = buf[pos >> 3];
    u8 hi         = p[1];
    lo            = (u8) (lo & ~(mask << shift)) | (value << shift);
    hi            = (u8) (hi & ~(mask >> (8 - shift))) | (value >> (8 - shift));
    buf[pos >> 3] = lo;
    p[1]          = hi;
    stream->pos += count;
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct BitStreamView {
    u32 pos;
    u32 size;
    u8 *buf;
} BitStreamView;

/* Writes the low count bits of value into the stream stream, by 32-bit words. */
void BitStream_WriteBits32(BitStreamView *stream, u32 value, s32 count) {
    u32 mask  = (1 << count) - 1;
    u32 pos   = stream->pos;
    u32 *p    = (u32 *) stream->buf + (pos >> 5);
    u32 shift = pos & 31;
    u32 lo    = p[0];
    u32 hi    = p[1];
    lo        = (lo & ~(mask << shift)) | (value << shift);
    hi        = (hi & ~(mask >> (32 - shift))) | (value >> (32 - shift));
    p[0]      = lo;
    p[1]      = hi;
    stream->pos += count;
}

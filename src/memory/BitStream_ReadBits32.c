/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct BitStreamView {
    u32 pos;
    u32 size;
    u8 *buf;
} BitStreamView;

/* Reads count bits (32 at most) from the bit stream stream by 32-bit words and advances the position. */
u32 BitStream_ReadBits32(BitStreamView *stream, s32 count) {
    u32 pos   = stream->pos;
    u32 *p    = (u32 *) stream->buf + (pos >> 5);
    u32 shift = pos & 31;
    u32 bits  = (p[0] >> shift) | (p[1] << (32 - shift));
    bits &= (1 << count) - 1;
    stream->pos = pos + count;
    return bits;
}

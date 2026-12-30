/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct BitStreamView {
    u32 pos;
    u32 size;
    u8 *buf;
} BitStreamView;

/* Reads count bits (8 at most) from the bit stream stream and advances the position. */
u8 BitStream_ReadBits8(BitStreamView *stream, s32 count) {
    u32 pos   = stream->pos;
    u8 *p     = stream->buf + (pos >> 3);
    u32 shift = pos & 7;
    u32 bits  = ((u32) p[0] >> shift) | (p[1] << (8 - shift));
    bits &= (1 << count) - 1;
    stream->pos = pos + count;
    return bits;
}

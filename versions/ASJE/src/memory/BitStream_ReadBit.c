/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct BitStreamView {
    u32 pos;
    u32 size;
    u8 *buf;
} BitStreamView;

/* Reads a single bit from the bit stream stream (position +0, size +4, buffer +8) and advances the position. */
u32 BitStream_ReadBit(BitStreamView *stream) {
    u32 pos     = stream->pos;
    u32 bits    = (u32) stream->buf[pos >> 3] >> (pos & 7);
    stream->pos = pos + 1;
    return bits & 1;
}

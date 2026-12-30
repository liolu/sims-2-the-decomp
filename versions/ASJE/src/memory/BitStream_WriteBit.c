/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct {
    u32 pos;
    u32 pad;
    u8 *buf;
} Bits;

/* Writes the bit arg1 into the bit stream stream and advances the position. */
void BitStream_WriteBit(Bits *stream, s32 arg1) {
    u32 bitPos;
    u8 *bytes;
    u32 shift;
    u8 oldByte;
    bitPos             = stream->pos;
    bytes              = stream->buf;
    shift              = bitPos & 7;
    oldByte            = bytes[bitPos >> 3];
    bytes[bitPos >> 3] = (u8) (oldByte & ~(1u << shift)) | (arg1 << shift);
    stream->pos        = stream->pos + 1;
}

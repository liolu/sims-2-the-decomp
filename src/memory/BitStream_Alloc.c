/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK Mem_Set(s32, M2C_UNK, u32);
M2C_UNK Mem_DeleteArray();
s32 Mem_NewArray(u32, M2C_UNK, M2C_UNK);

/* Allocates in the heap heap an empty buffer of bitCount bits for the stream stream, after freeing the old one. */
void BitStream_Alloc(BitStream *stream, s32 bitCount, M2C_UNK heap) {
    if (stream->buf != 0) {
        Mem_DeleteArray();
        stream->buf = 0;
    }
    stream->pos  = 0;
    stream->size = 0;
    stream->size = bitCount;
    stream->buf  = Mem_NewArray((u32) ((stream->size + 0x1F) & ~0x1F) >> 3, heap, 4);
    Mem_Set(stream->buf, 0, (u32) ((stream->size + 0x1F) & ~0x1F) >> 3);
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_DeleteArray();

/* Frees the buffer of the bit stream stream and resets position and size to zero. */
void BitStream_Free(void *stream) {
    if (M2C_FIELD(stream, s32 *, 8) != 0) {
        Mem_DeleteArray();
        M2C_FIELD(stream, s32 *, 8) = 0;
    }
    M2C_FIELD(stream, s32 *, 0) = 0;
    M2C_FIELD(stream, s32 *, 4) = 0;
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Mem_DeleteArray();

/* Bit stream destructor: frees its buffer and resets its fields to zero. */
void *BitStream_Dtor(void *stream) {
    if (M2C_FIELD(stream, s32 *, 8) != 0) {
        Mem_DeleteArray();
        M2C_FIELD(stream, s32 *, 8) = 0;
    }
    M2C_FIELD(stream, s32 *, 0) = 0;
    M2C_FIELD(stream, s32 *, 4) = 0;
    return stream;
}

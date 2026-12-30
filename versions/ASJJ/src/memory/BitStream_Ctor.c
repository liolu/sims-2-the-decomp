#include "m2c.h"

/* Bit stream constructor: position, size and buffer set to zero. */
void BitStream_Ctor(void *stream) {
    M2C_FIELD(stream, s32 *, 0) = 0;
    M2C_FIELD(stream, s32 *, 4) = 0;
    M2C_FIELD(stream, s32 *, 8) = 0;
}

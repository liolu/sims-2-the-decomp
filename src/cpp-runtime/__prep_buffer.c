/* compiler: 1.2/sp2p3  */
#include "m2c.h"

/* MSL library function: prepares the buffer of a stream. */
void __prep_buffer(void *file) {
    M2C_FIELD(file, s32 *, 0x24) = (s32) M2C_FIELD(file, s32 *, 0x1C);
    M2C_FIELD(file, s32 *, 0x28) = (s32) M2C_FIELD(file, s32 *, 0x20);
    M2C_FIELD(file, s32 *, 0x28) =
        (s32) (M2C_FIELD(file, s32 *, 0x28) - (M2C_FIELD(file, s32 *, 0x18) & M2C_FIELD(file, s32 *, 0x2C)));
    M2C_FIELD(file, s32 *, 0x34) = (s32) M2C_FIELD(file, s32 *, 0x18);
}

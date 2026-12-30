/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK __fill_mem();

/* MSL C library function: fills memory with a byte value. */
s32 memset(s32 dest) {
    __fill_mem();
    return dest;
}

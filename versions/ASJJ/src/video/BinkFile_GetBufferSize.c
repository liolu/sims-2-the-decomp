/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Rounds the requested buffer size size up to the next multiple of 0x1000 and returns it. */
s32 BinkFile_GetBufferSize(void *arg0, s32 size) {
    return (size + 0xFFF) & ~0xFFF;
}

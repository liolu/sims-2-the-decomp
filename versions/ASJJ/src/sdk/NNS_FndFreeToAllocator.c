/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Library function: frees a block through an allocator. */
void NNS_FndFreeToAllocator(void **allocator, s32 block) {
    M2C_FIELD(*allocator, M2C_UNK(**)(), 4)(allocator, block);
}

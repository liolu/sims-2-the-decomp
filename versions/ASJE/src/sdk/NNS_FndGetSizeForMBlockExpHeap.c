#include "m2c.h"

/* Returns the size in bytes of a block allocated in an expanded heap, read from the header placed before the
 * pointer block. */
s32 NNS_FndGetSizeForMBlockExpHeap(void *block) {
    return M2C_FIELD(block, s32 *, -0xC);
}

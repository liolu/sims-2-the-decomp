#include "m2c.h"

extern M2C_UNK data_02139f04;

/* Returns the NNS allocator of the main heap (heap 3). */
M2C_UNK *Mem_GetMainAllocator(void) {
    return &data_02139f04;
}

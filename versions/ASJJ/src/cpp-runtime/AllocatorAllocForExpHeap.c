#include "m2c.h"

M2C_UNK NNS_FndAllocFromExpHeapEx(s32, M2C_UNK, s32);

/* Library function: allocation callback of an allocator backed by an expanded heap. */
void AllocatorAllocForExpHeap(void *allocator, M2C_UNK size) {
    NNS_FndAllocFromExpHeapEx(M2C_FIELD(allocator, volatile s32 *, 4), size, M2C_FIELD(allocator, volatile s32 *, 8));
}

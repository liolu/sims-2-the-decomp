#include "m2c.h"

extern M2C_UNK data_0212b120;

/* Library function: initializes an allocator backed by an expanded heap. */
void NNS_FndInitAllocatorForExpHeap(void *allocator, s32 heap, s32 alignment) {
    M2C_FIELD(allocator, M2C_UNK **, 0)       = &data_0212b120;
    M2C_FIELD(allocator, volatile s32 *, 4)   = heap;
    M2C_FIELD(allocator, volatile s32 *, 8)   = alignment;
    M2C_FIELD(allocator, volatile s32 *, 0xC) = 0;
}

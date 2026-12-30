#include "m2c.h"

M2C_UNK NNS_FndFreeToExpHeap(s32);

/* Library function: free callback of an allocator backed by an expanded heap. */
void AllocatorFreeForExpHeap(void *arg0) {
    NNS_FndFreeToExpHeap(M2C_FIELD(arg0, s32 *, 4));
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"
typedef struct H {
    void *h;
    u8 pad[0x1c];
} H;
extern H gHeaps[];
extern s32 gScreen;
u16 NNS_FndSetGroupIDForExpHeap(void *, u16);
void *NNS_FndAllocFromExpHeapEx(void *, u32, s32);
void MIi_CpuClear32(s32, void *, u32);

/* Allocates size bytes in the heap heapId with the alignment alignment and zeroes them. */
void *Mem_AllocZeroed(u32 size, s32 heapId, s32 alignment) {
    volatile s32 z;
    void *block = gHeaps[heapId].h;
    NNS_FndSetGroupIDForExpHeap(block, heapId);
    if (gScreen == 0) {
        block = NNS_FndAllocFromExpHeapEx(block, size, alignment);
    } else {
        block = NNS_FndAllocFromExpHeapEx(block, size, -alignment);
    }
    if (block == NULL) {
        block = NULL;
    }
    if (block != NULL) {
        z = 0;
        MIi_CpuClear32(z, block, (size + (alignment - 1)) & ~(alignment - 1));
    }
    return block;
}

/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void NNS_FndSetGroupIDForExpHeap(M2C_UNK, M2C_UNK);
M2C_UNK NNS_FndAllocFromExpHeapEx(M2C_UNK, M2C_UNK, M2C_UNK);

extern M2C_UNK gHeaps;
extern s32 gScreen;

/* Allocates size bytes in the heap heap with the alignment alignment, without clearing them; copy of Mem_Alloc. */
s32 Mem_AllocRaw(s32 size, s32 heap, s32 alignment) {
    s32 heapHandle;
    s32 block;

    heapHandle = *((M2C_UNK *) ((s8 *) &gHeaps + (heap << 5)));
    NNS_FndSetGroupIDForExpHeap(heapHandle, (s32) (u16) heap);
    if (gScreen == 0) {
        block = NNS_FndAllocFromExpHeapEx(heapHandle, size, alignment);
    } else {
        block = NNS_FndAllocFromExpHeapEx(heapHandle, size, 0 - alignment);
    }
    if (block == 0) {
        block = 0;
    }
    return block;
}

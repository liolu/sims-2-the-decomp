/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 NNS_FndGetGroupIDForMBlockExpHeap();
s32 NNS_FndGetSizeForMBlockExpHeap(M2C_UNK);
M2C_UNK NNS_FndFreeToExpHeap(s32, M2C_UNK);
extern M2C_UNK gHeaps;

/* Frees the block block in its own heap and returns its size in bytes. */
s32 Mem_Free(M2C_UNK block) {
    s32 size;
    s32 heapHandle;

    heapHandle = *((M2C_UNK *) ((s8 *) &gHeaps + (NNS_FndGetGroupIDForMBlockExpHeap() << 5)));
    size       = NNS_FndGetSizeForMBlockExpHeap(block);
    NNS_FndFreeToExpHeap(heapHandle, block);
    return size;
}

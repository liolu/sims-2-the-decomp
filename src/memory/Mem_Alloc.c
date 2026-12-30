/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK NNS_FndSetGroupIDForExpHeap(s32, u16);
s32 NNS_FndAllocFromExpHeapEx(s32, M2C_UNK, s32);
extern u8 gHeaps;
extern s32 gScreen;

/* Allocates size bytes in the heap heap (0 to 4, 3 = main) with the alignment alignment; the secondary screen
 * allocates from the top. */
s32 Mem_Alloc(M2C_UNK size, s32 heap, s32 alignment) {
    s32 heapHandle;
    s32 block;

    heapHandle = *(s32 *) (&gHeaps + (heap << 5));
    NNS_FndSetGroupIDForExpHeap(heapHandle, (u16) heap);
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

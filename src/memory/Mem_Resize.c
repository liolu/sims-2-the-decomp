/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 NNS_FndGetGroupIDForMBlockExpHeap();
M2C_UNK NNS_FndResizeForMBlockExpHeap(s32, s32, M2C_UNK);
extern M2C_UNK gHeaps;

/* Changes the size of the block block to newSize bytes in its own heap and returns block. */
s32 Mem_Resize(s32 block, M2C_UNK newSize) {
    NNS_FndResizeForMBlockExpHeap(*((M2C_UNK *) ((s8 *) &gHeaps + (NNS_FndGetGroupIDForMBlockExpHeap() << 5))), block,
                                  newSize);
    return block;
}

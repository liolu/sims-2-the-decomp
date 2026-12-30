/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK NNS_FndAppendListObject(s32, void *);
M2C_UNK NNS_FndInitList(M2C_UNK *, M2C_UNK);
s32 FindListContainHeap(void *);
extern s32 data_021431bc;
extern M2C_UNK data_021431c0;

/* Library function: initializes the common header of a heap. */
void NNSi_FndInitHeapHead(void *heap, s32 signature, s32 heapStart, s32 heapEnd, u16 optFlag) {
    M2C_FIELD(heap, s32 *, 0)    = signature;
    M2C_FIELD(heap, s32 *, 0x18) = heapStart;
    M2C_FIELD(heap, s32 *, 0x1C) = heapEnd;
    M2C_FIELD(heap, s32 *, 0x20) = 0;
    M2C_FIELD(heap, s32 *, 0x20) = (s32) (M2C_FIELD(heap, s32 *, 0x20) & ~0xFF);
    M2C_FIELD(heap, s32 *, 0x20) = (s32) (M2C_FIELD(heap, s32 *, 0x20) | (u8) optFlag);
    NNS_FndInitList(heap + 0xC, 4);
    if (data_021431bc == 0) {
        NNS_FndInitList(&data_021431c0, 4);
        data_021431bc = 1;
    }
    NNS_FndAppendListObject(FindListContainHeap(heap), heap);
}

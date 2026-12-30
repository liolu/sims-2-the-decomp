/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ecf70Obj {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} Func020ecf70Obj;

M2C_UNK NNS_FndAllocFromExpHeapEx(s32, M2C_UNK, s32);

/* Library function: allocation callback of an allocator backed by an expanded heap. */
void AllocatorAllocForExpHeap(Func020ecf70Obj *allocator, M2C_UNK size) {
    NNS_FndAllocFromExpHeapEx(allocator->unk_04, size, allocator->unk_08);
}

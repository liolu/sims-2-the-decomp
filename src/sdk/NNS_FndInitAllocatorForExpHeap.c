/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func020ecf00Obj {
    void *unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} Func020ecf00Obj;

/* Library function: initializes an allocator backed by an expanded heap. */
void NNS_FndInitAllocatorForExpHeap(void *allocator, s32 heap, s32 alignment) {
    Func020ecf00Obj *obj = allocator;
    obj->unk_00          = &data_0212b260;
    obj->unk_04          = heap;
    obj->unk_08          = alignment;
    obj->unk_0C          = 0;
}

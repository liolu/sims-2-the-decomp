#include "m2c.h"

typedef struct Func020ECF60Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func020ECF60Obj;

M2C_UNK NNS_FndFreeToExpHeap(s32);

/* Library function: free callback of an allocator backed by an expanded heap. */
void AllocatorFreeForExpHeap(void *arg0) {
    Func020ECF60Obj *obj = arg0;

    NNS_FndFreeToExpHeap(obj->unk_04);
}

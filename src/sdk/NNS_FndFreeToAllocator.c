/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ECF20Obj Func020ECF20Obj;

typedef struct Func020ECF20VTable {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void (*unk_04)(Func020ECF20Obj *self, s32 arg1);
} Func020ECF20VTable;

struct Func020ECF20Obj {
    /* 0x00 */ Func020ECF20VTable *vtable;
};

/* Library function: frees a block through an allocator. */
void NNS_FndFreeToAllocator(void **allocator, s32 block) {
    Func020ECF20Obj *obj = (Func020ECF20Obj *) allocator;

    obj->vtable->unk_04(obj, block);
}

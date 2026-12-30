#include "m2c.h"

typedef struct Func02045ff0Obj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
} Func02045ff0Obj;

/* Parallel list node constructor: value and four links (+0 to +0x10) set to zero. */
void CListManagerParallel_NodeCtor(void *self) {
    Func02045ff0Obj *node = self;

    node->unk_04 = 0;
    node->unk_08 = 0;
    node->unk_00 = 0;
    node->unk_0C = 0;
    node->unk_10 = 0;
}

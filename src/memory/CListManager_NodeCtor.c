#include "m2c.h"

typedef struct Func02045530Obj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Func02045530Obj;

/* List node constructor: value, next and previous set to zero. */
void CListManager_NodeCtor(void *self) {
    Func02045530Obj *node = (Func02045530Obj *) self;

    node->unk_04 = 0;
    node->unk_08 = 0;
    node->unk_00 = 0;
}

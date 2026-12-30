#include "m2c.h"

typedef struct Func02018794Obj {
    u8 unk_00[8];
    s32 unk_08;
} Func02018794Obj;

/* Returns the next sibling (+8) of a controller tree node. */
s32 ListNode_GetNext(void *node) {
    Func02018794Obj *obj = node;

    return obj->unk_08;
}

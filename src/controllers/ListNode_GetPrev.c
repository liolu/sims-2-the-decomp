#include "m2c.h"

typedef struct Func02018784Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func02018784Obj;

/* Returns the previous sibling (+4) of a controller tree node. */
s32 ListNode_GetPrev(void *node) {
    Func02018784Obj *obj = node;

    return obj->unk_04;
}

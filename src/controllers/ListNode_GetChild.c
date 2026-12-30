#include "m2c.h"

typedef struct Func0201877CObj {
    u8 unk_00[0xC];
    s32 unk_0C;
} Func0201877CObj;

/* Returns the first child (+0xC) of a controller tree node. */
s32 ListNode_GetChild(void *node) {
    Func0201877CObj *obj = node;

    return obj->unk_0C;
}

#include "m2c.h"

typedef struct Func0201878CObj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func0201878CObj;

/* Returns the parent (+0x10) of a controller tree node. */
s32 ListNode_GetParent(void *node) {
    Func0201878CObj *obj = node;
    return obj->unk_10;
}

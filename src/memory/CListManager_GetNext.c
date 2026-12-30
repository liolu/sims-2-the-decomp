#include "m2c.h"

typedef struct Func020455E8Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func020455E8Obj;

/* Returns the node following node; a non-zero wrap wraps around to the head of the list. */
s32 CListManager_GetNext(void *self, void *node, s32 wrap) {
    s32 next;

    next = ((Func020455E8Obj *) node)->unk_04;
    if ((wrap != 0) && (next == 0)) {
        next = ((Func020455E8Obj *) self)->unk_04;
    }
    return next;
}

#include "m2c.h"

typedef struct Func020455CCObj {
    u8 unk_00[0x8];
    s32 unk_08;
} Func020455CCObj;

/* Returns the node preceding node; a non-zero wrap wraps around to the tail of the list. */
s32 CListManager_GetPrev(void *self, void *node, s32 wrap) {
    Func020455CCObj *fallback = self;
    Func020455CCObj *obj      = node;
    s32 prev;

    prev = obj->unk_08;
    if ((wrap != 0) && (prev == 0)) {
        prev = fallback->unk_08;
    }
    return prev;
}

#include "classes.h"
#include "m2c.h"

/* Returns the node following node; a non-zero wrap wraps around to the head of the list. */
s32 CListManager_GetNext(CListManager *self, void *node, s32 wrap) {
    s32 next;

    next = M2C_FIELD(node, s32 *, 4);
    if ((wrap != 0) && (next == 0)) {
        next = self->head;
    }
    return next;
}

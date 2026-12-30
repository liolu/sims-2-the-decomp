#include "classes.h"
#include "m2c.h"

/* Returns the node preceding node; a non-zero wrap wraps around to the tail of the list. */
s32 CListManager_GetPrev(CListManager *self, void *node, s32 wrap) {
    s32 var_r1;

    var_r1 = M2C_FIELD(node, s32 *, 8);
    if ((wrap != 0) && (var_r1 == 0)) {
        var_r1 = self->tail;
    }
    return var_r1;
}

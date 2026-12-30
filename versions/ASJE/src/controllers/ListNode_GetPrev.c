#include "m2c.h"

/* Returns the previous sibling (+4) of a controller tree node. */
s32 ListNode_GetPrev(void *node) {
    return M2C_FIELD(node, s32 *, 4);
}

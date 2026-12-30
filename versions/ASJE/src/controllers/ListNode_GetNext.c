#include "m2c.h"

/* Returns the next sibling (+8) of a controller tree node. */
s32 ListNode_GetNext(void *node) {
    return M2C_FIELD(node, s32 *, 8);
}

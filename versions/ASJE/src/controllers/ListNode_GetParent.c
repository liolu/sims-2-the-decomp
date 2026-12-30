#include "m2c.h"

/* Returns the parent (+0x10) of a controller tree node. */
s32 ListNode_GetParent(void *node) {
    return M2C_FIELD(node, s32 *, 0x10);
}

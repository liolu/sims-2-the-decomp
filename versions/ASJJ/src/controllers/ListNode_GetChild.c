#include "m2c.h"

/* Returns the first child (+0xC) of a controller tree node. */
s32 ListNode_GetChild(void *node) {
    return M2C_FIELD(node, s32 *, 12);
}

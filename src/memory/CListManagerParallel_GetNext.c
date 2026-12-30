/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

void *CListManagerParallel_GetEndNode(void *, void *, M2C_UNK);

/* Returns the node following node, taking the parallel chains (+0xC) into account; a non-zero wrap wraps to the
 * head. */
s32 CListManagerParallel_GetNext(CListManagerParallel *self, ParallelNode *node, s32 wrap) {
    s32 next;

    if (node == NULL) {
        return 0;
    }
    next = (s32) node->nextParallel;
    if (next == 0) {
        next = M2C_FIELD(CListManagerParallel_GetEndNode(self, node, 2), s32 *, 4);
    }
    if ((wrap != 0) && (next == 0)) {
        next = (s32) self->head;
    }
    return next;
}

/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

void *CListManagerParallel_GetEndNode(void *, void *, M2C_UNK);

/* Returns the node preceding node, taking the parallel chains (+0xC) into account; a non-zero wrap wraps to the
 * tail. */
s32 CListManagerParallel_GetPrev(CListManagerParallel *self, ParallelNode *node, s32 wrap) {
    s32 prev;

    if (node == NULL) {
        return 0;
    }
    prev = (s32) node->nextParallel;
    if (prev == 0) {
        prev = M2C_FIELD(CListManagerParallel_GetEndNode(self, node, 2), s32 *, 8);
    }
    if ((wrap != 0) && (prev == 0)) {
        prev = self->tail;
    }
    return prev;
}

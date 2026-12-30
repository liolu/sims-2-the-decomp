/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Puts the node node as the only element if the list self is empty, and returns 1 in that case. */
s32 CListManager_InsertIfEmpty(CListManager *self, void *node) {
    s32 isEmpty;

    if ((void *) self->head == NULL) {
        isEmpty = 1;
    } else {
        isEmpty = 0;
    }
    if (isEmpty != 0) {
        M2C_FIELD(((void *) self), void **, 8) = node;
        M2C_FIELD(((void *) self), void **, 4) = (void *) M2C_FIELD(((void *) self), void **, 8);
        M2C_FIELD(node, s32 *, 4)              = 0;
        M2C_FIELD(node, s32 *, 8)              = 0;
    }
    return isEmpty;
}

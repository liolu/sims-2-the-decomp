/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Hooks the node node at the end of the list self, searching for the end from the node start. */
void CListManager_InsertLast(CListManager *self, ListNode *node, void *start) {
    s32 isEmpty;
    ListNode *last;
    ListNode *next;

    last = start;
    if (last == NULL) {
        last = (void *) self->tail;
    }
    if ((void *) self->head == NULL) {
        isEmpty = 1;
    } else {
        isEmpty = 0;
    }
    if (isEmpty != 0) {
        M2C_FIELD(((void *) self), void **, 8) = ((void *) node);
        M2C_FIELD(((void *) self), void **, 4) = (void *) M2C_FIELD(((void *) self), void **, 8);
        node->next                             = 0;
        node->prev                             = NULL;
    }
    if (isEmpty != 0) {
        return;
    }
    next = last->next;
    if (next != NULL) {
        do {
            last = next;
            next = next->next;
        } while (next != NULL);
    }
    node->prev = last;
    node->next = 0;
    last->next = node;
    if (last == (void *) self->tail) {
        M2C_FIELD(((void *) self), void **, 8) = ((void *) node);
    }
}

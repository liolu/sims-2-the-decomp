/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void *CControllerManager_NextNode(u8 *a, void *b, void *c, s32 d);

/* Walks the tree and returns the node that holds controller controller, or 0. */
void *CControllerManager_FindNode(CControllerManager *self, s32 controller) {
    void *next;
    void *head;
    void *node;
    node = (void *) self->headNode;
    head = node;
    while (node != NULL) {
        next = CControllerManager_NextNode(((u8 *) self), head, node, 0);
        if (*(s32 *) node == controller) {
            return node;
        }
        node = next;
    }
    return NULL;
}

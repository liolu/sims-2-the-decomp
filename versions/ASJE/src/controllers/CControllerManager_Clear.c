/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CControllerManager_NextNode(void *, void *, void *, s32);
void CControllerManager_PurgeKilled(void *);
void CListManagerParallel_Clear(void *);

/* Empties the tree: destroys all the manager's controllers and resets the head and current node. */
void CControllerManager_Clear(CControllerManager *self) {
    void *node;
    void *head;
    void *nextNode;
    u8 *ctrl;
    head = (void *) self->headNode;
    node = head;
    if (head != 0) {
        do {
            nextNode = (void *) CControllerManager_NextNode(self, head, node, 0);
            ctrl     = *(u8 **) node;
            node     = nextNode;
            ctrl[18] |= 1;
        } while (nextNode != 0);
    }
    CControllerManager_PurgeKilled(self);
    CListManagerParallel_Clear(self);
}

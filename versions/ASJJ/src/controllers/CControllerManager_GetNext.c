/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CControllerManager_NextNode(void *, s32, s32, s32);

/* Returns the node after node in the controller tree. If wrap is non-zero, wraps back to the head (+4) at the end. */
s32 CControllerManager_GetNext(CControllerManager *self, s32 node, s32 wrap) {
    s32 nextNode;
    nextNode = CControllerManager_NextNode(self, self->headNode, node, 0);
    if (wrap == 0) {
        return nextNode;
    }
    if (nextNode == 0) {
        nextNode = self->headNode;
    }
    return nextNode;
}

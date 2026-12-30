/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CControllerManager_UpdateBranch(void *, void *);
M2C_UNK CControllerManager_PurgeKilled(void *);

/* Per-frame update: runs the actor's whole controller tree, then destroys the controllers marked for death. */
void CControllerManager_Update(CControllerManager *self) {
    void *nextNode;
    void *node;

    node = (void *) self->headNode;
    if (node == NULL) {
        return;
    }
    nextNode = M2C_FIELD(node, void **, 4);
    if (nextNode != NULL) {
        do {
            node     = nextNode;
            nextNode = M2C_FIELD(nextNode, void **, 4);
        } while (nextNode != NULL);
    }
    CControllerManager_UpdateBranch(self, node);
    CControllerManager_PurgeKilled(self);
}

#include "m2c.h"

M2C_UNK CControllerManager_CountSubtree();

/* Returns the total number of controllers in the tree, counting from the manager head (+4). */
void CControllerManager_CountNodes(void) {
    CControllerManager_CountSubtree();
}

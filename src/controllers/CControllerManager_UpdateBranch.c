/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 CControllerManager_UpdateController(void *, s32);
extern s32 *CControllerManager_FindSibling(void *, s32 *, s32, s32);
void CControllerManager_UpdateBranch(void *arg0, s32 *arg1);

/* Recursively updates a branch of controllers starting from the lastSibling sibling, children included. */
void CControllerManager_UpdateBranch(void *self, s32 *node) {
    s32 *sibling;
    s32 *lastSibling;
    s32 v;

    if (node == 0) {
        return;
    }
    v       = *node;
    sibling = CControllerManager_FindSibling(self, node, v, 0);
    if (sibling != 0) {
        while (sibling != 0) {
            lastSibling = sibling;
            sibling     = CControllerManager_FindSibling(self, sibling, v, 0);
        }
        CControllerManager_UpdateBranch(self, lastSibling);
        return;
    }
    if (CControllerManager_UpdateController(self, v) == 0) {
        return;
    }
    for (sibling = CControllerManager_FindSibling(self, node, v, 1); sibling != 0;
         sibling = CControllerManager_FindSibling(self, sibling, v, 1)) {
        CControllerManager_UpdateBranch(self, sibling);
    }
}

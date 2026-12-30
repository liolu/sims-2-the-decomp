/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void GPMenu_CTabInteract_RefreshTarget(s32, s32);

/* If the Interact tab is open, redraws the name, image and actions of actor actor when it is the current target. */
void GPMenu_CCore_RefreshTarget(GPMenu_CCore *self, s32 actor) {
    if (self->currentTab != 0) {
        return;
    }
    GPMenu_CTabInteract_RefreshTarget(self->interactTab, actor);
}

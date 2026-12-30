/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK GPMenu_CTabInteract_TriggerFirstAction(s32);

/* If the Interact tab is open and locked on a target (+0x6C = 1), runs the first action of this target again. */
void GPMenu_CCore_TriggerFirstAction(GPMenu_CCore *self) {
    if (self->currentTab != 0) {
        return;
    }
    if (self->lockMode != 1) {
        return;
    }
    GPMenu_CTabInteract_TriggerFirstAction(self->interactTab);
}

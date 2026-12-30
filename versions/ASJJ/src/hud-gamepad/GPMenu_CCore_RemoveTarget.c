#include "classes.h"
#include "m2c.h"

M2C_UNK GPMenu_CTabInteract_RemoveTarget(s32);

/* Removes actor arg1 from the target list of the Interact tab (+0x34); to call when it disappears or is no longer
 * usable. */
void GPMenu_CCore_RemoveTarget(GPMenu_CCore *core) {
    GPMenu_CTabInteract_RemoveTarget(core->interactTab);
}

/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

/* Copies the saved action list (+0x18, count +0x14) back into the active list (+0x10, count +8) at the end of a
 * use. */
void IInteractable_RestoreActions(void *self) {
    s32 index;
    u8 actionId;
    void *entry;

    index                                 = 0;
    ((IInteractable *) self)->actionCount = (s32) ((IInteractable *) self)->savedActionCount;
    if ((s32) ((IInteractable *) self)->actionCount > 0) {
        do {
            entry    = self + index;
            actionId = M2C_FIELD(entry, u8 *, 0x18);
            index += 1;
            M2C_FIELD(entry, u8 *, 0x10) = actionId;
        } while (index < (s32) ((IInteractable *) self)->actionCount);
    }
    ((IInteractable *) self)->insertIndex = ((IInteractable *) self)->actionCount;
}

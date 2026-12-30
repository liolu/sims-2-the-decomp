#include "game.h"
#include "m2c.h"

/* Saves the active actions (+0x10, count +8) into +0x18 and +0x14, then empties the list; called when a use
 * starts. */
void IInteractable_SaveActions(void *self) {
    s32 index;
    u8 actionId;
    void *entry;

    index = 0;
    if ((s32) ((IInteractable *) self)->actionCount > 0) {
        do {
            entry    = self + index;
            actionId = M2C_FIELD(entry, u8 *, 0x10);
            index += 1;
            M2C_FIELD(entry, u8 *, 0x18) = actionId;
        } while (index < (s32) ((IInteractable *) self)->actionCount);
    }
    ((IInteractable *) self)->savedActionCount = ((IInteractable *) self)->actionCount;
    ((IInteractable *) self)->actionCount      = 0;
    ((IInteractable *) self)->insertIndex      = 0;
}

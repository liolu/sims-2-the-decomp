#include "m2c.h"

M2C_UNK NpcTask_CancelForNpc();

/* Call from a flirty guest (text 0x8FE): another guest got them out of the freezer; cancels all of their current
 * quests. */
void GuestEvent_FreezerSavedByOtherFlirty(void) {
    NpcTask_CancelForNpc();
}

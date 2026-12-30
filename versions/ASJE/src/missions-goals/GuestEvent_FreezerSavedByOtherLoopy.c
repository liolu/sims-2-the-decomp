#include "m2c.h"

M2C_UNK NpcTask_CancelForNpc();

/* Call from a loopy guest (text 0x900): another guest got them out of the freezer; cancels all of their current
 * quests. */
void GuestEvent_FreezerSavedByOtherLoopy(void) {
    NpcTask_CancelForNpc();
}

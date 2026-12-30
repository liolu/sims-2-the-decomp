#include "m2c.h"

M2C_UNK NpcTask_CancelForNpc();

/* Call from a sad guest (text 0x8FF): another guest got them out of the freezer; cancels all of their current
 * quests. */
void GuestEvent_FreezerSavedByOtherSad(void) {
    NpcTask_CancelForNpc();
}

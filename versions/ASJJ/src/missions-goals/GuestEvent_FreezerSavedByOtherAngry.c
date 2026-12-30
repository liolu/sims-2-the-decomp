#include "m2c.h"

M2C_UNK NpcTask_CancelForNpc();

/* Call from an angry guest (text 0x8FD): another guest got them out of the freezer; cancels all of their current
 * quests. */
void GuestEvent_FreezerSavedByOtherAngry(void) {
    NpcTask_CancelForNpc();
}

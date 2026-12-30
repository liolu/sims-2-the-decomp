#include "m2c.h"

M2C_UNK NpcTask_CancelForNpc();

/* Call from a happy guest (text 0x8FC): another guest got them out of the freezer; cancels all of their current
 * quests. */
void GuestEvent_FreezerSavedByOtherHappy(void) {
    NpcTask_CancelForNpc();
}

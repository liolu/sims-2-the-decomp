/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Looks for the request of NPC npcId in the three slots at State+0x301C; writes the s16 value to amount and the
 * script to arg3, returns 1 if found. */
s32 Npc_GetActionRequest(u8 *requests, s32 npcId, s32 *amount, u8 *arg3) {
    u32 i;

    for (i = 0; i < 3; i++) {
        if (npcId == requests[(i << 2) + 0x78]) {
            if (amount != NULL) {
                *amount = *(s16 *) (requests + (i << 2) + 0x7A);
            }
            if (arg3 != NULL) {
                *arg3 = requests[(i << 2) + 0x79];
            }
            return 1;
        }
    }
    return 0;
}

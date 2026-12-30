/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Looks for the gift expected by NPC npcId (two slots at State+0x3028); writes the item to item and the script to
 * arg3, returns 1 if found. */
s32 Npc_GetGiftRequest(u8 *requests, s32 npcId, u16 *item, u8 *arg3) {
    u32 i;

    for (i = 0; i < 2; i++) {
        if (npcId == requests[(i << 2) + 0x84]) {
            if (item != NULL) {
                *item = *(u16 *) (requests + (i << 2) + 0x86);
            }
            if (arg3 != NULL) {
                *arg3 = requests[(i << 2) + 0x85];
            }
            return 1;
        }
    }
    return 0;
}

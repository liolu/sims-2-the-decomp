/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Records for NPC npcId the amount amount and script script in one of the three slots at State+0x301C; amount 0
 * clears the request. */
void Npc_SetActionRequest(u8 *requests, s32 npcId, s32 amount, s32 script) {
    u32 i;
    u8 *slot;
    slot = 0;
    for (i = 0; i < 3; i++) {
        if (requests[0x78 + i * 4] == npcId) {
            slot = requests + 0x78 + i * 4;
            break;
        }
    }
    if (slot == 0) {
        for (i = 0; i < 3; i++) {
            if (requests[0x78 + i * 4] == 0x3F) {
                slot = requests + 0x78 + i * 4;
                break;
            }
        }
    }
    if (slot == 0) {
        return;
    }
    if (amount == 0) {
        slot[0]             = 0x3F;
        *(u16 *) (slot + 2) = 0;
        slot[1]             = 0;
        return;
    }
    slot[0]             = (u8) npcId;
    *(u16 *) (slot + 2) = (u16) amount;
    slot[1]             = (u8) script;
}

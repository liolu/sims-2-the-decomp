/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Records that NPC npcId expects item item, with script script; item 0x14B clears the request. */
void Npc_SetGiftRequest(u8 *requests, u8 npcId, u16 item, u8 script) {
    u8 *slot;
    u32 i;

    slot = 0;
    for (i = 0; i < 2; i++) {
        if (npcId == requests[0x84 + i * 4]) {
            slot = requests + 0x84 + i * 4;
            break;
        }
    }
    if (slot == 0) {
        for (i = 0; i < 2; i++) {
            if (requests[0x84 + i * 4] == 0x3F) {
                slot = requests + 0x84 + i * 4;
                break;
            }
        }
    }
    if (slot == 0) {
        return;
    }
    if (item == 0x14B) {
        slot[0]             = 0x3F;
        *(u16 *) (slot + 2) = 0x14B;
        slot[1]             = 0;
        return;
    }
    slot[0]             = npcId;
    *(u16 *) (slot + 2) = item;
    slot[1]             = script;
}

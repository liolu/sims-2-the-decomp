/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Returns 1 if a quest with questId id questId is active for NPC npcId (-1 = any). */
s32 Npc_HasQuest(s32 npcList, s32 questId, s32 npcId) {
    s32 temp_r4;
    u8 var_r5;

    var_r5 = 0;
loop_1:
    temp_r4 = (var_r5 * 0x4C) + npcList;
    if ((M2C_FIELD(temp_r4, u8 *, 0xA41) != 0) && (questId == M2C_FIELD(temp_r4, s32 *, 0xA38))) {
        if (npcId == -1) {
            return 1;
        }
        if (npcId == M2C_FIELD(temp_r4, u16 *, 0xA3C)) {
            return 1;
        }
        goto block_7;
    }
block_7:
    var_r5 += 1;
    if ((u32) var_r5 >= 0xAU) {
        return 0;
    }
    goto loop_1;
}

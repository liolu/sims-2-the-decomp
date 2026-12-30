/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
M2C_UNK Text_GetString(s32);
M2C_UNK Npc_GetActionRequest(s32, s32, void *, s32);
M2C_UNK Text_SetFirstNumber(s32);
extern s32 gState;

/* Text of the NPC action: for 3, text 0x79B + mood of the NPC (record +0x1A: impress, calm...); for 7, adds the
 * amount asked. */
void CInteractableNPC_GetActionText(CInteractableNPC *self, s32 action) {
    u8 *actionPtr;
    u8 actionId;
    s32 amount;
    s32 stateAddr;
    u16 npcId;
    actionPtr = (u8 *) self + 0x10 + action;
    actionId  = *actionPtr;
    if (actionId == 3) {
        npcId     = self->actor->id;
        stateAddr = *(s32 *) &gState;
        Text_GetString(*(u8 *) (stateAddr + npcId * 0x2C + 0x2000 + 0x1fe) + 0x79B);
        return;
    }
    if (actionId == 7) {
        npcId     = self->actor->id;
        stateAddr = *(s32 *) &gState;
        Npc_GetActionRequest(stateAddr + 0x2fac, npcId, &amount, 0);
        Text_SetFirstNumber(amount);
    }
    Text_GetString(*actionPtr + 0x735);
}

/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

s32 Npc_GetActionRequest(s32, u8, M2C_UNK, M2C_UNK);
M2C_UNK Npc_SetActionRequest(s32, u8, s16, u8);
s32 Npc_GetConversation(s32);
M2C_UNK IInteractable_RemoveAction(void *, M2C_UNK);
extern s32 gState;

/* Script command 0x25: records for NPC p2 the value p0 (s16) and p3 (three slots, State+0x3024) and adds action 7
 * to its interaction. */
void Script_OpSetNpcRequest(s32 context, void *params) {
    u8 *actionBytes;
    u8 *slotPtr;
    s32 actionId;
    s32 slot;
    s32 hadRequest;
    u8 temp_r1;
    void *temp_r0;
    void *interact;
    void *actor;

    hadRequest = 0;
    if (Npc_GetActionRequest(gState + 0x2fac, M2C_FIELD(params, u8 *, 2), 0, 0) == 1) {
        hadRequest = 1;
    }
    Npc_SetActionRequest(gState + 0x2fac, M2C_FIELD(params, u8 *, 2), M2C_FIELD(params, s16 *, 0), M2C_FIELD(params, u8 *, 3));
    actor = M2C_FIELD(((M2C_FIELD(params, u8 *, 2) * 0x2C) + gState), void **, 0x2208);
    if (actor == NULL) {
        return;
    }
    if (Npc_GetConversation(gState + 0x2fac) != 0xD8) {
        IInteractable_RemoveAction(((CActor *) actor)->interactable, 6);
    }
    if (hadRequest != 0) {
        return;
    }
    interact    = ((CActor *) actor)->interactable;
    actionBytes = (u8 *) interact;
    slot        = ((IInteractable *) interact)->actionCount;
    if (slot > (s32) ((IInteractable *) interact)->insertIndex) {
        do {
            slotPtr  = actionBytes + (slot - 1);
            actionId = slotPtr[0x10];
            slotPtr  = actionBytes + slot;
            slot -= 1;
            slotPtr[0x10] = actionId;
        } while (slot > (s32) ((IInteractable *) interact)->insertIndex);
    }
    M2C_FIELD((interact + ((IInteractable *) interact)->insertIndex), s8 *, 0x10) = 7;
    ((IInteractable *) interact)->insertIndex = (s32) (((IInteractable *) interact)->insertIndex + 1);
    ((IInteractable *) interact)->actionCount = (s32) (((IInteractable *) interact)->actionCount + 1);
}

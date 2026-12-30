/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Npc_GetConversation();
M2C_UNK Npc_SetConversation();
M2C_UNK Npc_GetActionRequest();
M2C_UNK IInteractable_RemoveAction();
extern u8 gState;

/* Script command 0x19: gives NPC p0 conversation p1 (0xD8 = none) with p2 to p4, table State+0x2FA4, and updates
 * its action. */
void Script_OpSetNpcConversation(s32 unused0, u8 *params) {
    s32 hadNone;
    s32 oldConversation;
    u8 *actor;
    u8 *interact;
    s32 slot;
    u8 *slotPtr;
    s32 actionId;

    hadNone         = 0;
    oldConversation = Npc_GetConversation((*(u8 **) &gState) + 0x2FA4, params[0]);
    if (oldConversation == 0xD8) {
        hadNone = 1;
    }
    Npc_SetConversation((*(u8 **) &gState) + 0x2FA4, params[0], params[1], params[2], params[3], params[4], 0);
    if (Npc_GetActionRequest((*(u8 **) &gState) + 0x2FA4, params[0], 0, 0) != 0) {
        return;
    }
    actor = *(u8 **) ((*(u8 **) &gState) + params[0] * 0x2C + 0x2200);
    if (actor == 0) {
        return;
    }
    if (Npc_GetConversation((*(u8 **) &gState) + 0x2FA4, *(u16 *) (actor + 0xA)) == 0xD8) {
        IInteractable_RemoveAction(*(u8 **) (actor + 0x130), 6);
        return;
    }
    if (hadNone == 0) {
        return;
    }
    interact = *(u8 **) (actor + 0x130);
    slot     = *(s32 *) (interact + 8);
    if (slot > 0) {
        do {
            slotPtr  = interact + (slot - 1);
            actionId = slotPtr[0x10];
            slotPtr  = interact + slot;
            slot -= 1;
            slotPtr[0x10] = actionId;
        } while (slot > 0);
    }
    interact[0x10]            = 6;
    *(s32 *) (interact + 0xC) = *(s32 *) (interact + 0xC) + 1;
    *(s32 *) (interact + 8)   = *(s32 *) (interact + 8) + 1;
}

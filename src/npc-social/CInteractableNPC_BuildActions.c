/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

s32 State_GetFlag(s32 *, s32);
s32 Npc_GetActionRequest(s32 *, u16, s32, s32);
s32 Npc_GetConversation(s32 *, u16);
extern u8 *gState;
extern GameWorld *gWorld;

/* Adds the possible actions of NPC npc from its record at State +0x21DC: +0x10 equals 1 to check in, 2 for
 * departure, 5 to evict; then payment, conversation, social and gift. */
void CInteractableNPC_BuildActions(u8 *self, CActor *npc) {
    u8 *bytes = self;
    u8 *record;
    u8 *slot;
    s32 action;
    s32 i;
    s32 value;
    s32 insertAt;
    u32 npcId;

    if (*(u32 *) gState & 0x20) {
        return;
    }
    npcId  = npc->id;
    record = gState + 0x21dc + npcId * 0x2c;
    if (record[0x1a] == 6) {
        return;
    }
    if (npcId == 0x17) {
        value = gWorld->roomId;
        if (value >= 0x16 && value <= 0x17) {
            return;
        }
    }
    if (*(s32 *) (record + 0x10) == 1) {
        i        = ((CInteractableNPC *) bytes)->actionCount;
        insertAt = ((CInteractableNPC *) bytes)->insertIndex;
        if (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex)) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
            } while (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex));
        }
        bytes[insertAt + 0x10]                    = 0x2d;
        ((CInteractableNPC *) bytes)->insertIndex = ((CInteractableNPC *) bytes)->insertIndex + 1;
        ((CInteractableNPC *) bytes)->actionCount = ((CInteractableNPC *) bytes)->actionCount + 1;
    }
    if (Npc_GetActionRequest((s32 *) ((GameState *) gState)->conversations, npc->id, 0, 0) == 1) {
        i        = ((CInteractableNPC *) bytes)->actionCount;
        insertAt = ((CInteractableNPC *) bytes)->insertIndex;
        if (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex)) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
            } while (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex));
        }
        bytes[insertAt + 0x10]                    = 7;
        ((CInteractableNPC *) bytes)->insertIndex = ((CInteractableNPC *) bytes)->insertIndex + 1;
        ((CInteractableNPC *) bytes)->actionCount = ((CInteractableNPC *) bytes)->actionCount + 1;
    } else if (Npc_GetConversation((s32 *) ((GameState *) gState)->conversations, npc->id) != 0xd8) {
        i        = ((CInteractableNPC *) bytes)->actionCount;
        insertAt = ((CInteractableNPC *) bytes)->insertIndex;
        if (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex)) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
            } while (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex));
        }
        bytes[insertAt + 0x10]                    = 6;
        ((CInteractableNPC *) bytes)->insertIndex = ((CInteractableNPC *) bytes)->insertIndex + 1;
        ((CInteractableNPC *) bytes)->actionCount = ((CInteractableNPC *) bytes)->actionCount + 1;
    }
    if (State_GetFlag((s32 *) gState, 0x33) != 0 && State_GetFlag((s32 *) gState, 0x34) == 0) {
        if (((CInteractableNPC *) bytes)->actor->id == 0x15) {
            return;
        }
    }
    i        = ((CInteractableNPC *) bytes)->actionCount;
    insertAt = ((CInteractableNPC *) bytes)->insertIndex;
    if (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex)) {
        do {
            slot   = bytes + (i - 1);
            action = slot[0x10];
            slot   = bytes + i;
            i -= 1;
            slot[0x10] = action;
        } while (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex));
    }
    bytes[insertAt + 0x10]                    = 3;
    ((CInteractableNPC *) bytes)->insertIndex = ((CInteractableNPC *) bytes)->insertIndex + 1;
    ((CInteractableNPC *) bytes)->actionCount = ((CInteractableNPC *) bytes)->actionCount + 1;
    i                                         = ((CInteractableNPC *) bytes)->actionCount;
    insertAt                                  = ((CInteractableNPC *) bytes)->insertIndex;
    if (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex)) {
        do {
            slot   = bytes + (i - 1);
            action = slot[0x10];
            slot   = bytes + i;
            i -= 1;
            slot[0x10] = action;
        } while (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex));
    }
    bytes[insertAt + 0x10]                    = 5;
    ((CInteractableNPC *) bytes)->insertIndex = ((CInteractableNPC *) bytes)->insertIndex + 1;
    ((CInteractableNPC *) bytes)->actionCount = ((CInteractableNPC *) bytes)->actionCount + 1;
    record                                    = ((GameState *) gState)->npcs;
    record                                    = record + npc->id * 0x2c;
    value                                     = *(s32 *) (record + 0x10);
    if (value == 2) {
        i        = ((CInteractableNPC *) bytes)->actionCount;
        insertAt = ((CInteractableNPC *) bytes)->insertIndex;
        if (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex)) {
            do {
                slot   = bytes + (i - 1);
                action = slot[0x10];
                slot   = bytes + i;
                i -= 1;
                slot[0x10] = action;
            } while (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex));
        }
        bytes[insertAt + 0x10]                    = 0x2e;
        ((CInteractableNPC *) bytes)->insertIndex = ((CInteractableNPC *) bytes)->insertIndex + 1;
        ((CInteractableNPC *) bytes)->actionCount = ((CInteractableNPC *) bytes)->actionCount + 1;
        return;
    }
    if (value != 5) {
        return;
    }
    i        = ((CInteractableNPC *) bytes)->actionCount;
    insertAt = ((CInteractableNPC *) bytes)->insertIndex;
    if (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex)) {
        do {
            slot   = bytes + (i - 1);
            action = slot[0x10];
            slot   = bytes + i;
            i -= 1;
            slot[0x10] = action;
        } while (i > (insertAt = ((CInteractableNPC *) bytes)->insertIndex));
    }
    bytes[insertAt + 0x10]                    = 0x48;
    ((CInteractableNPC *) bytes)->insertIndex = ((CInteractableNPC *) bytes)->insertIndex + 1;
    ((CInteractableNPC *) bytes)->actionCount = ((CInteractableNPC *) bytes)->actionCount + 1;
}

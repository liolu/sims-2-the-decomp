/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 gState;
void Npc_ClearConversation(u8 *p, u8 v);
void Pocket_RemoveItemAt(u8 *p, s32 v);

/* Conversation 0x43 only: with 3 metal bars in pockets (items 0x12D copper, 0x12E silver, 0x12F gold), takes them
 * and switches to 0x45, otherwise to 0x44. */
void CTextConversationMenu_TakeMetalBars(CTextConversationMenu *self) {
    s32 slot;
    s32 barCount;
    GameState *state;
    s32 pocketTotal;

    if (self->conversationId != 0x43) {
        return;
    }
    barCount       = 0;
    ((u8 *) state) = *(u8 **) &gState;
    slot           = barCount;
    pocketTotal    = state->pocketCount;
    if (pocketTotal > 0) {
        do {
            if ((u32) (u16) (((u16 *) state->pockets)[slot] + 0xFED3) <= 2U) {
                barCount += 1;
            }
            slot += 1;
        } while (slot < pocketTotal);
    }
    if (barCount >= 3) {
        self->conversationId = 0x45;
        self->doneFlag       = 0x1A;
        barCount             = 3;
        Npc_ClearConversation(*(u8 **) &gState + 0x2FA4, self->npcId);
        slot           = 0;
        ((u8 *) state) = *(u8 **) &gState;
        if (state->pocketCount <= 0) {
            return;
        }
        do {
            if ((u32) (u16) (((u16 *) state->pockets)[slot] + 0xFED3) <= 2U) {
                Pocket_RemoveItemAt(state->player, slot);
                barCount -= 1;
                slot -= 1;
                if (barCount == 0) {
                    return;
                }
            }
            slot += 1;
            ((u8 *) state) = *(u8 **) &gState;
        } while (slot < state->pocketCount);
        return;
    }
    self->conversationId = 0x44;
}

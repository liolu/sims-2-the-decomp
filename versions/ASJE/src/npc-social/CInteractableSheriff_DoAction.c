/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

void Game_ShowPopup(s32, s32, s32, s32, s32, s32);
void Npc_CompleteJailQuest(u8 *);
void IInteractable_RemoveAction(u8 *, s32);
extern s32 gGame;
extern u8 *gState;

static inline void ins(u8 *p, s32 val) {
    s32 i;
    s32 v;
    u8 *t;
    i = *(s32 *) (p + 8);
    if (i > *(s32 *) (p + 0xC)) {
        do {
            t = p + (i - 1);
            v = t[0x10];
            t = p + i;
            i -= 1;
            t[0x10] = v;
        } while (i > *(s32 *) (p + 0xC));
    }
    t                  = p + *(s32 *) (p + 0xC);
    t[0x10]            = val;
    *(s32 *) (p + 0xC) = *(s32 *) (p + 0xC) + 1;
    *(s32 *) (p + 8)   = *(s32 *) (p + 8) + 1;
}

/* Sheriff: 0x5F pays a $200 bail and frees the NPC, 0x3F sells one badge for $10, 0x40 sells ten for $100 (stock
 * at State +0x25). */
s32 CInteractableSheriff_DoAction(u8 *self, s32 action) {
    u8 *state;
    u8 *wallet;
    s32 amount;
    u8 actionId;

    actionId = self[action + 0x10];
    switch (actionId) {
        case 0x5F:
            state  = gState;
            amount = *(s32 *) (state + 0x2000 + 0xF60);
            wallet = state + 0x2F60;
            if (amount >= 0xC8) {
                *(s32 *) wallet = amount - 0xC8;
                amount          = *(s32 *) wallet;
                if (amount > 0xF423F) {
                    *(s32 *) wallet = 0xF423F;
                } else if (amount < 0) {
                    *(s32 *) wallet = 0;
                }
                *(s32 *) (wallet + 8) = *(s32 *) (wallet + 8) + 0xC8;
                amount                = *(s32 *) (wallet + 8);
                if (amount > 0xF423F || amount < 0) {
                    *(s32 *) (wallet + 8) = 0xF423F;
                }
                Npc_CompleteJailQuest(((GameState *) gState)->npcs);
                IInteractable_RemoveAction(self, 0x5F);
                return 4;
            }
            Game_ShowPopup(gGame, 0x139, -1, 0, 0, 1);
            return 0;
        case 0x40:
            state                             = gState;
            wallet                            = state + 0x2F60;
            *(s32 *) (state + 0x2000 + 0xF60) = *(s32 *) (state + 0x2000 + 0xF60) + 0x64;
            amount                            = *(s32 *) (state + 0x2000 + 0xF60);
            if (amount > 0xF423F) {
                *(s32 *) wallet = 0xF423F;
            } else if (amount < 0) {
                *(s32 *) wallet = 0;
            }
            wallet[0xC]           = 1;
            *(s32 *) (wallet + 4) = *(s32 *) (wallet + 4) + 0x64;
            amount                = *(s32 *) (wallet + 4);
            if (amount > 0xF423F || amount < 0) {
                *(s32 *) (wallet + 4) = 0xF423F;
            }
            ((GameState *) gState)->player[13]    = ((GameState *) gState)->player[13] - 0xA;
            ((IInteractable *) self)->actionCount = 0;
            ((IInteractable *) self)->insertIndex = 0;
            if ((u32) ((GameState *) gState)->player[13] >= 0xA) {
                ins(self, 0x40);
            }
            if ((u32) ((GameState *) gState)->player[13] >= 1) {
                ins(self, 0x3F);
            }
            return 4;
        case 0x3F:
            state                             = gState;
            wallet                            = state + 0x2F60;
            *(s32 *) (state + 0x2000 + 0xF60) = *(s32 *) (state + 0x2000 + 0xF60) + 0xA;
            amount                            = *(s32 *) (state + 0x2000 + 0xF60);
            if (amount > 0xF423F) {
                *(s32 *) wallet = 0xF423F;
            } else if (amount < 0) {
                *(s32 *) wallet = 0;
            }
            wallet[0xC]           = 1;
            *(s32 *) (wallet + 4) = *(s32 *) (wallet + 4) + 0xA;
            amount                = *(s32 *) (wallet + 4);
            if (amount > 0xF423F || amount < 0) {
                *(s32 *) (wallet + 4) = 0xF423F;
            }
            ((GameState *) gState)->player[13]    = ((GameState *) gState)->player[13] - 1;
            ((IInteractable *) self)->actionCount = 0;
            ((IInteractable *) self)->insertIndex = 0;
            if ((u32) ((GameState *) gState)->player[13] >= 0xA) {
                ins(self, 0x40);
            }
            if ((u32) ((GameState *) gState)->player[13] >= 1) {
                ins(self, 0x3F);
            }
            return 4;
        default:
            return 2;
    }
}

/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Game_OpenMenu(s32, M2C_UNK, M2C_UNK, s32, s32, s32);
M2C_UNK Game_ShowPopup(s32, s32, M2C_UNK, s32, s32, s32);
s32 IInteractable_DoAction();
M2C_UNK Sound_PlayAt(M2C_UNK, s32);
extern s32 gLotteryPrizes[];
extern s32 gLotteryPrices[];
extern s32 gGame;
extern u8 *gState;

/* Buys a $1, $5 or $10 ticket (0x54 to 0x56, price gLotteryPrices), then opens menu 0x11 CScratchPlayMenu with the
 * value 10, 50 or 100 from gLotteryPrizes. */
s32 CInteractableLottery_DoAction(CInteractableLottery *self, s32 action) {
    u8 *slotPtr;
    s32 actionId;
    s32 ticketType;
    s32 cost;
    s32 balance;
    s32 delta;
    s32 value;
    s32 state;
    s32 *wallet;
    slotPtr  = (u8 *) self + action;
    actionId = slotPtr[0x10];
    switch (actionId) {
        case 0x54:
        case 0x55:
        case 0x56: {
            state      = (s32) gState;
            ticketType = actionId - 0x54;
            cost       = gLotteryPrices[ticketType];
            balance    = *(s32 *) (state + 0x2000 + 0xf68);
            wallet     = (s32 *) &((GameState *) state)->money;
            if (balance < cost) {
                Game_ShowPopup(gGame, 0x139, -1, 0, 0, 1);
                return 0;
            }
            delta   = -cost;
            *wallet = balance + delta;
            value   = *wallet;
            if (value > 0xf423f) {
                *wallet = 0xf423f;
            } else if (value < 0) {
                *wallet = 0;
            }
            if (delta > 0) {
                *((u8 *) wallet + 0xc) = 1;
                wallet[1]              = wallet[1] + delta;
                value                  = wallet[1];
                if (value > 0xf423f || value < 0) {
                    wallet[1] = 0xf423f;
                }
            } else {
                wallet[2] = wallet[2] - delta;
                value     = wallet[2];
                if (value > 0xf423f || value < 0) {
                    wallet[2] = 0xf423f;
                }
            }
            Sound_PlayAt(0xfc, (s32) self->actor + 0x78);
            Game_OpenMenu(gGame, 0x11, 1, ticketType, (s32) self->actor, gLotteryPrizes[ticketType]);
            return 2;
        }
        default:
            return IInteractable_DoAction(self, action);
    }
}

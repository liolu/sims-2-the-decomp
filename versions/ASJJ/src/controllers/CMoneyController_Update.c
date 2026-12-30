/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u8 *gState;

/* Adds +0x28 to the money (State +0x2F68, 0 to 999999) and to the earned (+0x2F64) or spent (+0x2F68) totals, then
 * ends. */
void CMoneyController_Update(CMoneyController *self) {
    GameState *state;
    u8 *r3;
    s32 newMoney;
    u8 *moneyPtr;
    s32 amount;
    s32 v;

    ((u8 *) state)                           = gState;
    amount                                   = self->amount;
    newMoney                                 = *(s32 *) ((u8 *) state + 0x2000 + 0xf68);
    newMoney                                 = newMoney + amount;
    *(s32 *) ((u8 *) state + 0x2000 + 0xf68) = newMoney;
    r3                                       = (u8 *) state + 0x2000;
    v                                        = *(volatile s32 *) (r3 + 0xf68);
    moneyPtr                                 = (u8 *) &state->money;
    if (v > 0xf423f) {
        *(s32 *) moneyPtr = 0xf423f;
    } else if (v < 0) {
        *(s32 *) moneyPtr = 0;
    }
    if (amount > 0) {
        *(u8 *) (moneyPtr + 0xc) = 1;
        *(s32 *) (moneyPtr + 4)  = *(s32 *) (moneyPtr + 4) + amount;
        v                        = *(volatile s32 *) (moneyPtr + 4);
        if (v > 0xf423f || v < 0) {
            *(s32 *) (moneyPtr + 4) = 0xf423f;
        }
    } else {
        *(s32 *) (moneyPtr + 8) = *(s32 *) (moneyPtr + 8) - amount;
        v                       = *(volatile s32 *) (moneyPtr + 8);
        if (v > 0xf423f || v < 0) {
            *(s32 *) (moneyPtr + 8) = 0xf423f;
        }
    }
    self->finished = 1;
}

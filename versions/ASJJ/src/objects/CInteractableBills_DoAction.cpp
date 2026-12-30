/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
};

extern "C" {
void Game_ShowPopup(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void Bills_MarkPaid(u8 *a);
extern s32 gGame;
extern u8 *gState;

/* Pays the bills: removes from the money (State +0x2F68) the amount at State +0x41F4, resets the bills and removes
 * the pile. Popup 0x139 if too expensive. */
s32 CInteractableBills_DoAction(VA *self) {
    u8 *stateBytes;
    s32 *moneyPtr;
    s32 balance;
    s32 billAmount;
    s32 delta;
    s32 moneyMax;
    u8 *q;

    stateBytes = gState;
    billAmount = *(u16 *) (stateBytes + 0x4100 + 0xf4);
    balance    = *(s32 *) (stateBytes + 0x2000 + 0xf68);
    moneyPtr   = (s32 *) (stateBytes + 0x2f68);
    if (balance >= billAmount) {
        delta     = 0 - billAmount;
        *moneyPtr = balance + delta;
        balance   = *moneyPtr;
        moneyMax  = 0xF423F;
        if (balance > moneyMax) {
            *moneyPtr = moneyMax;
        } else if (balance < 0) {
            *moneyPtr = 0;
        }
        if (delta > 0) {
            *(u8 *) (moneyPtr + 3) = 1;
            moneyPtr[1]            = moneyPtr[1] + delta;
            balance                = moneyPtr[1];
            if (balance > 0xF423F || balance < 0) {
                moneyPtr[1] = 0xF423F;
            }
        } else {
            moneyPtr[2] = moneyPtr[2] - delta;
            balance     = moneyPtr[2];
            if (balance > 0xF423F || balance < 0) {
                moneyPtr[2] = 0xF423F;
            }
        }
        Bills_MarkPaid(gState + 0x41ec);
        q                                             = *(u8 **) ((u8 *) self + 4);
        *(s32 *) (q + 4)                              = *(s32 *) (q + 4) & ~1;
        *(s32 *) (*(u8 **) ((u8 *) self + 4) + 0x130) = 0;
        if (self != 0) {
            self->f1();
        }
    } else {
        Game_ShowPopup(gGame, 0x139, -1, 0, 0, 1);
        return 0;
    }
    return 4;
}
}

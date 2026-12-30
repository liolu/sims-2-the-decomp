/* compiler: 1.2/sp3 -O2,p */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern GameState *gState;

/* Prepares the bills of a new game: start time, no amount, and +0xC at -1 (not started yet). */
void Bills_Init(BillState *bills) {
    s32 slot;
    slot                   = 0;
    bills->lastBillTime    = gState->now;
    bills->lastSeizureTime = 0x80000000;
    bills->amountDue       = 0;
    bills->unk_A           = 0;
    bills->weeksDue        = -1;
    do {
        M2C_FIELD((u8 *) bills + slot, s8 *, 0x10) = 0x4B;
        slot += 1;
    } while (slot < 4);
}

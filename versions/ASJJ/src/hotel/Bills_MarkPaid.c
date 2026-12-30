#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameState *gState;

/* After payment: resets the amount (+8) and the number of weeks due (+0xC) to 0, and records the payment time
 * (+0). */
void Bills_MarkPaid(BillState *bills) {
    bills->amountDue    = 0;
    bills->weeksDue     = 0;
    bills->lastBillTime = gState->now;
}

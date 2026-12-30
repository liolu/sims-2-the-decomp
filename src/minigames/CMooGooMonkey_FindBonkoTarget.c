/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Computer player: looks for a monkey for Bonko, one without its own bet and with no card or a card of 4 or more;
 * stores the target and returns 1. */
s32 CMooGooMonkey_FindBonkoTarget(CMooGooMonkey *self) {
    s32 found;
    s32 monkeyIndex;
    u8 *monkeyRec;
    u32 c;
    u32 t;
    u8 *betRec;
    s32 cardValue;
    u8 *playerRec;

    c           = self->currentPlayer;
    found       = 0;
    monkeyIndex = 0;
    monkeyRec   = ((u8 *) self);
    betRec      = (u8 *) self + c;
    playerRec   = (u8 *) self + 0x159 + c * 0x28;
loop:
    if (!(monkeyRec[0x58] & 1) && (monkeyIndex != (((u32) (playerRec[0] << 28)) >> 28)) && (betRec[0x53] == 0)) {
        c = monkeyRec[0x56];
        if (c != 0) {
            t = monkeyRec[0x48 + (s32) (c - 1)];
            if (((s32) t >= 0x30) && ((s32) t <= 0x31)) {
                cardValue = 0;
            } else {
                cardValue = ((s32) t % 8) + 1;
            }
            if (cardValue >= 4) {
                found = 1;
            } else {
                goto next;
            }
        } else {
            found = 1;
        }
    } else {
    next:
        monkeyIndex += 1;
        monkeyRec += 0x2C;
        betRec += 0x2C;
        if (monkeyIndex < 6) {
            goto loop;
        }
    }
    if (found != 0) {
        self->cardMover->unk_9E = (s8) monkeyIndex;
    }
    return found;
}

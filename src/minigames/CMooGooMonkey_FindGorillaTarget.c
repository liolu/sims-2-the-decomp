/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Computer player: looks for a monkey where to play King Gorilla, either a low card under its own bet or a high
 * card without its bet; stores the target and returns 1. */
s32 CMooGooMonkey_FindGorillaTarget(CMooGooMonkey *self) {
    s32 found;
    s32 monkeyIndex;
    u8 *monkeyRec;
    u32 c;
    s32 t;
    u8 *betRec;
    s32 cardValue;
    s32 betCount;
    u8 *playerRec;

    c           = self->currentPlayer;
    found       = 0;
    monkeyIndex = 0;
    monkeyRec   = ((u8 *) self);
    betRec      = (u8 *) self + c;
    playerRec   = (u8 *) self + 0x159 + c * 0x28;
    while (monkeyIndex < 6) {
        if (!(monkeyRec[0x58] & 1) && (monkeyIndex != (((u32) (playerRec[0] << 28)) >> 28)) && ((c = monkeyRec[0x56]) != 0)) {
            t        = monkeyRec[(s32) (c - 1) + 0x48];
            betCount = betRec[0x53];
            if (t >= 0x30 && t <= 0x31) {
                cardValue = found;
            } else {
                cardValue = (t % 8) + 1;
            }
            if (betCount > 0 && cardValue < 4) {
                break;
            }
            if (betCount == 0 && cardValue >= 4) {
                break;
            }
        }
        monkeyIndex += 1;
        monkeyRec += 0x2C;
        betRec += 0x2C;
    }
    if (monkeyIndex < 6) {
        found                   = 1;
        self->cardMover->unk_9E = (s8) monkeyIndex;
    }
    return found;
}

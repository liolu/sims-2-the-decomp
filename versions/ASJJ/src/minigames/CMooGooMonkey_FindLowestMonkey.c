/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 data_ov010_02152a00;
extern u8 data_ov010_02152a04;

/* When every remaining monkey has a card, stores at +0x10 the one with the lowest card and returns 1; a tie or a
 * missing card returns 0. */
u8 CMooGooMonkey_FindLowestMonkey(CMooGooMonkey *self) {
    u8 *bp;
    u8 result;
    s32 tie;
    s32 lowest;
    s32 t;
    u8 *q;
    u8 cardCount;
    s32 cardValue;
    s32 i;
    u8 a;
    s32 k;
    u8 b;
    u8 values[6];
    u8 *monkeyRec;
    s32 eliminated;

    result = 0;
    tie    = 0;
    lowest = 0;
    if (self->turnStep == 0) {
        i         = 0;
        monkeyRec = ((u8 *) self);
        while (1) {
            eliminated = monkeyRec[0x58] & 1;
            if (!eliminated && monkeyRec[0x56] == 0) {
                break;
            }
            cardCount = monkeyRec[0x56];
            cardValue = 0;
            t         = (monkeyRec + (cardCount - 1))[0x48];
            if (cardCount != 0) {
                if (t < 0x30 || t > 0x31) {
                    cardValue = (t % 8) + 1;
                }
            } else if (eliminated) {
                cardValue = 0xFF;
            }
            values[i] = cardValue;
            monkeyRec += 0x2C;
            i += 1;
            if (i >= 6) {
                break;
            }
        }
        if (i == 6) {
            for (k = 1, bp = values + 1; k < 6; k++, bp++) {
                a = values[lowest];
                b = *bp;
                if (b < a) {
                    lowest = k;
                    tie    = 0;
                } else if (b == a) {
                    tie = 1;
                }
            }
            if (tie == 0) {
                self->lowestMonkey = lowest;
                result             = 1;
            } else if (!(self->gameFlags & 0x80) && data_ov010_02152a04 == 0 && self->playerChoice == 0 &&
                       data_ov010_02152a00 == 0) {
                self->state        = 2;
                self->nextState    = 0xD;
                self->tutorialPage = 6;
                self->gameFlags    = self->gameFlags | 0x80;
            }
        }
    }
    return result;
}

/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Computer player: returns 1 if card card helps it, high (4 or more) on a monkey where it has bet, or low on
 * another monkey. */
s32 CMooGooMonkey_IsCardUseful(u8 *self, s32 card) {
    s32 useful   = 0;
    s32 isHigh   = 1;
    u8 curPlayer = ((CMooGooMonkey *) self)->currentPlayer;
    s32 cardValue;
    s32 monkeyOffset;
    s32 betCount;
    u8 *monkeyRec;
    u8 *q;
    u8 cardCount;
    s32 topCard;
    s32 topValue;

    if (card >= 0x30 && card <= 0x31) {
        cardValue = 0;
    } else {
        cardValue = card % 8 + 1;
    }
    if (cardValue < 4) {
        isHigh = 0;
    }
    monkeyOffset = (card / 8) * 0x2C;
    betCount     = self[monkeyOffset + curPlayer + 0x53];
    if ((betCount > 0 && isHigh != 0) || (betCount == 0 && isHigh == 0)) {
        monkeyRec = self + monkeyOffset;
        cardCount = monkeyRec[0x56];
        if (cardCount != 0) {
            q       = monkeyRec + (cardCount - 1);
            topCard = q[0x48];
            if (topCard >= 0x30 && topCard <= 0x31) {
                topValue = 0;
            } else {
                topValue = topCard % 8 + 1;
            }
            if ((topValue < 4 && isHigh != 0) || (topValue >= 4 && isHigh == 0)) {
                useful = 1;
            }
        } else {
            useful = 1;
        }
    }
    return useful;
}

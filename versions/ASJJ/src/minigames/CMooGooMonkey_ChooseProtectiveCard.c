/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

/* Computer: looks for a higher card to save its most threatened monkey where it has at least 2 fruits; writes card
 * and slot, returns 1 if found. */
s32 CMooGooMonkey_ChooseProtectiveCard(u8 *self, s32 *outCard, s32 *outSlot) {
    s32 found;
    s32 idx;
    u8 *handPtr;
    s32 i;
    u8 pileCount;
    s32 topCard;
    s32 value;
    s32 best;
    u8 *monkeyPtr;
    u8 *pilePtr;
    s32 bestMonkey;
    s32 handOffset;
    s32 card;
    u8 *betPtr;
    s32 j;
    u8 playerIndex;

    playerIndex = ((CMooGooMonkey *) self)->currentPlayer;
    found       = 0;
    i           = 0;
    monkeyPtr   = self;
    betPtr      = self + playerIndex;
    best        = 4;
    bestMonkey  = 6;
    do {
        pileCount = monkeyPtr[0x56];
        if (pileCount == 0) {
            value = 4;
        } else {
            pilePtr = monkeyPtr + (pileCount - 1);
            topCard = pilePtr[0x48];
            if (topCard >= 0x30 && topCard <= 0x31) {
                value = 0;
            } else {
                value = topCard % 8 + 1;
            }
        }
        if (betPtr[0x53] >= 2 && value < best) {
            best       = value;
            bestMonkey = i;
        }
        i += 1;
        monkeyPtr += 0x2C;
        betPtr += 0x2C;
    } while (i < 6);
    if (bestMonkey < 6) {
        handOffset = playerIndex * 0x28;
        handPtr    = self + handOffset;
        j          = 0;
        do {
            *outCard = handPtr[0x154];
            card     = *outCard;
            if (card < 0x30) {
                idx = card / 8;
                if (card >= 0x30 && card <= 0x31) {
                    value = 0;
                } else {
                    value = card % 8 + 1;
                }
                if (idx == bestMonkey) {
                    if (value > best) {
                        best     = value;
                        found    = 1;
                        *outSlot = j;
                    }
                }
            } else if (card >= 0x32 && card <= 0x35 && found == 0) {
                found                                       = 1;
                ((CMooGooMonkey *) self)->cardMover->unk_9E = bestMonkey;
                *outSlot                                    = j;
            }
            j += 1;
            handPtr += 1;
        } while (j < 5);
        if (found != 0) {
            *outCard = self[handOffset + *outSlot + 0x154];
        }
    }
    return found;
}

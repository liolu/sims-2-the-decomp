/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CMooGooMonkey_FindAttackCard(void *, s32, s32);

/* Computer: if another player leads, picks a card against the monkey that leader bet the most on; writes card and
 * slot, returns 1 if found. */
s32 CMooGooMonkey_ChooseAttackCard(CMooGooMonkey *self, s32 *outCard, s32 outSlot) {
    u8 playerIndex;
    s32 found;
    s32 bestMonkey;
    s32 attackCard;
    s32 leader;
    s32 bestBet;
    s32 index;
    u8 score;
    u8 *playerPtr;
    u8 *leaderBets;
    u8 *ownBets;
    u8 *handBase;

    playerIndex = self->currentPlayer;
    found       = 0;
    bestBet     = 0;
    index       = 0;
    playerPtr   = ((u8 *) self);
    leader      = 3;
    bestMonkey  = 6;
    do {
        score = playerPtr[0x15A];
        playerPtr += 0x28;
        if (score > bestBet) {
            leader  = index;
            bestBet = score;
        }
        index += 1;
    } while (index < 3);
    if (leader != playerIndex && leader < 3) {
        handBase   = (u8 *) self + 0x159;
        bestBet    = 0;
        index      = 0;
        leaderBets = (u8 *) self + leader;
        ownBets    = (u8 *) self + playerIndex;
        do {
            if (leaderBets[0x53] > bestBet && ownBets[0x53] < 2U &&
                index != (u32) (*(handBase + playerIndex * 0x28) << 0x1C) >> 0x1C) {
                attackCard = CMooGooMonkey_FindAttackCard(self, index, outSlot);
                if (attackCard < 0x36) {
                    *outCard   = attackCard;
                    bestBet    = leaderBets[0x53];
                    bestMonkey = index;
                }
            }
            index += 1;
            leaderBets += 0x2C;
            ownBets += 0x2C;
        } while (index < 6);
        if (bestMonkey < 6) {
            found = 1;
        }
    }
    return found;
}

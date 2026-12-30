/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 cards[0xe];
    u8 n;
    u8 pad[0x2c - 0xf];
} Hand;
typedef struct {
    u8 cards[7];
    u8 flags;
    u8 pad[0x28 - 8];
} Row;
typedef struct {
    u8 pad0[0x48];
    Hand hands[4];
    u8 padh[0x154 - 0x48 - 0xb0];
    Row rows[2];
    u8 pad1[0x1b4 - 0x154 - 0x50];
    u8 *p1b4;
    u8 pad2[0x1e6 - 0x1b8];
    u8 sel;
} Game;

static inline s32 Rank(s32 c) {
    if (c >= 0x30 && c <= 0x31) {
        return 0;
    }
    return c % 8 + 1;
}

/* Computer player: looks for the card most harmful to monkey player (low card of its color, Bonko or King
 * Gorilla); stores the hand slot in slotOut, returns 0x36 if none. */
s32 CMooGooMonkey_FindAttackCard(Game *g, s32 player, s32 *slotOut) {
    s32 lowestValue;
    s32 c;
    s32 monkeyIndex;
    s32 n;
    s32 v;
    s32 i;
    s32 bestCard;
    s32 curPlayer;
    s32 cardValue;

    n         = g->hands[player].n;
    bestCard  = 0x36;
    curPlayer = g->sel;
    if (n == 0) {
        v = 4;
    } else {
        v = Rank(g->hands[player].cards[(u32) (n - 1)]);
    }
    lowestValue = v;
    i           = 0;
    do {
        c = g->rows[curPlayer].cards[i];
        if (c < 0x30) {
            monkeyIndex = c / 8;
            cardValue   = Rank(c);
            if (monkeyIndex == player && v >= 4) {
                if (cardValue < lowestValue) {
                    lowestValue = cardValue;
                    bestCard    = c;
                    *slotOut    = i;
                }
            }
        } else if (c < 0x34 && (c < 0x32 || n > 0) && v > 0 && !(g->rows[curPlayer].flags & 2)) {
            g->p1b4[0x9e] = player;
            *slotOut      = i;
            bestCard      = c;
            g->rows[curPlayer].flags |= 2;
            break;
        }
        i++;
    } while (i < 5);
    return bestCard;
}

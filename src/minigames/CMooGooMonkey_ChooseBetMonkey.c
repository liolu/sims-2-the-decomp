/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Computer: picks the monkey to bet on, the one it holds the most cards of value 4 or more for; writes its number
 * to outMonkey, returns 1 if found. */
s32 CMooGooMonkey_ChooseBetMonkey(u8 *self, s32 *outMonkey) {
    s32 i;
    s32 ret;
    s32 counts[6];
    s32 monkey;
    s32 card;
    u8 *hand;
    s32 spaceLeft;
    u8 playerIndex;
    s32 count;
    s32 k;
    s32 j;
    s32 best;
    s32 value;
    s32 cardIndex;

    playerIndex = self[0x1E6];
    ret         = 0;
    i           = ret;
    do {
        counts[i] = ret;
        i++;
    } while (i < 6);
    cardIndex = ret;
    hand      = self + playerIndex * 0x28;
    do {
        card = hand[0x154];
        if (card < 0x30) {
            monkey = card / 8;
            if (card >= 0x30 && card <= 0x31) {
                value = 0;
            } else {
                value = card % 8 + 1;
            }
            if (value >= 4) {
                counts[monkey]++;
            }
        }
        cardIndex++;
        hand++;
    } while (cardIndex < 5);
    best = 0;
    j    = 0;
    do {
        count = counts[j];
        if (count > best) {
            spaceLeft = 0;
            if ((self[0x58] & 1) == 0) {
                k = 0;
                do {
                    if (((u8 **) (self + 0x38))[k][0x80] == 0) {
                        spaceLeft = 1;
                        break;
                    }
                    k++;
                } while (k < 4);
            }
            if (spaceLeft != 0) {
                best       = count;
                *outMonkey = j;
            }
        }
        j++;
        self += 0x2c;
    } while (j < 6);
    if (best > 0) {
        ret = 1;
    }
    return ret;
}

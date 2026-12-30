/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 data_ov010_02152da0;
s32 WH_GetCurrentAid(void);
void CMooGooMonkey_SetCardSprite(void *, void *, s32);

/* After monkey monkey is eliminated, replaces its cards (monkey x 8 to +7) in the hands of the 3 players with
 * cards from the draw pile, or 0xFF if the pile is empty. */
void CMooGooMonkey_ReplaceMonkeyCards(CMooGooMonkey *self, s32 monkey) {
    s32 lastCard;
    s32 i;
    s32 j;
    s32 k;
    u8 *playerRec;
    s32 firstCard;
    s32 heldCard;
    s32 hideCard;
    u8 *p2;

    firstCard = monkey << 3;
    playerRec = ((u8 *) self);
    lastCard  = firstCard + 7;
    for (i = 0; i < 3; i++, playerRec += 0x28) {
        for (j = 0; j < 5; j++) {
            heldCard = playerRec[j + 0x154];
            if (heldCard < firstCard || heldCard > lastCard) {
                continue;
            }
            if (self->drawIndex >= self->deckSize) {
                playerRec[j + 0x154] = 0xff;
            } else {
                playerRec[j + 0x154] = (self->deck)[self->drawIndex];
                self->drawIndex      = self->drawIndex + 1;
            }
            CMooGooMonkey_SetCardSprite(self, ((void **) playerRec)[0x4f + j], playerRec[j + 0x154]);

            hideCard = 0;
            if (data_ov010_02152da0 != 0) {
                if (i != WH_GetCurrentAid()) {
                    hideCard = 1;
                }
            }
            if (hideCard || (playerRec[0x15b] & 1)) {
                *(s32 *) (((u8 **) playerRec)[0x4f + j] + 4) &= ~1;
                p2 = *(u8 **) (((u8 **) playerRec)[0x4f + j] + 0x74);
                *(s32 *) (p2 + 4) &= ~1;
            }

            if ((self->gameFlags & 1) && !(playerRec[0x15b] & 1)) {
                *(s32 *) (((u8 **) playerRec)[0x4f + j] + 4) &= ~1;
                p2 = *(u8 **) (((u8 **) playerRec)[0x4f + j] + 0x74);
                *(s32 *) (p2 + 4) &= ~1;
            }

            k = 0;
            do {
                if (playerRec[k + 0x154] != 0xff) {
                    break;
                }
                k++;
            } while (k < 5);
            if (k >= 5) {
                playerRec[0x15b] |= 4;
            }
        }
    }
}

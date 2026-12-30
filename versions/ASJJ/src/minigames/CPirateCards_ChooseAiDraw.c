/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
M2C_UNK Random_GetUpTo(s32);
M2C_UNK CListManager_GetCount(void *);
M2C_UNK CListManager_GetTail(void *);
M2C_UNK CPirateCards_DrawCard(void *, void *, void *, s32, s32);
M2C_UNK CPirateCards_RefreshDiscardPile(void *);

/* The computer opponent takes the discard pile if its top card is already in its hand, else draws from the deck,
 * with some randomness. */
void CPirateCards_ChooseAiDraw(void *self) {
    CPirateCards *game;
    s32 takeDiscard;
    u8 i;
    s32 stride;
    u16 *p;
    u16 *q;

    ((u8 *) game) = (u8 *) self;
    takeDiscard   = Random_GetUpTo(1);
    if (CListManager_GetCount((u8 *) game + 0x58) != 0) {
        p      = *(u16 **) CListManager_GetTail((u8 *) game + 0x58);
        stride = 0x14;
        for (i = 0; i < 10; i++) {
            q = *(u16 **) ((u8 *) game + i * stride + 0x188);
            if (q != 0 && *p == *q) {
                takeDiscard = 1;
                break;
            }
        }
    }
    if (takeDiscard == 0) {
        takeDiscard = 1;
        if (CPirateCards_DrawCard(game, (u8 *) game + 0x24, (u8 *) game + 0x188, 0, 1) != 0) {
            game->phase = takeDiscard;
        }
    } else {
        if (CPirateCards_DrawCard(game, (u8 *) game + 0x58, (u8 *) game + 0x188, 0, 0) != 0) {
            CPirateCards_RefreshDiscardPile(game);
        }
    }
}

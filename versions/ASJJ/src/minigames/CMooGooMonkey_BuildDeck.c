/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 Mem_AllocZeroed(u8, s32, s32);
extern u8 data_ov010_02152a04;

/* Builds the draw pile (+0x1C4, size +0x1E5): 48 cards, 8 per monkey, plus 0, 2, 4 or 6 special cards depending on
 * the level. */
void CMooGooMonkey_BuildDeck(CMooGooMonkey *self) {
    s32 cardIndex = 0;
    s32 specialCount;
    s32 count;
    s32 value;
    s32 firstCard;
    s32 monkey;
    u8 *deck;

    self->deckSize  = 0;
    specialCount    = 0;
    count           = 0;
    self->drawIndex = 0;
    do {
        count += 1;
        self->deckSize += 8;
    } while (count < 6);
    switch (data_ov010_02152a04) {
        case 4:
            specialCount = 6;
            break;
        case 2:
            specialCount = 2;
            break;
        case 3:
            specialCount = 4;
            break;
    }
    self->deckSize = (u8) (self->deckSize + specialCount);
    self->deck     = (u8 *) Mem_AllocZeroed(self->deckSize, 3, 4);
    monkey         = 0;
    firstCard      = 0;
    do {
        value = 0;
        do {
            deck            = self->deck;
            deck[cardIndex] = (u8) (value + firstCard);
            value += 1;
            cardIndex += 1;
        } while (value < 8);
        monkey += 1;
        firstCard += 8;
    } while (monkey < 6);
    count = 0;
    if (specialCount <= 0) {
        return;
    }
    do {
        deck            = self->deck;
        deck[cardIndex] = (u8) (count + 0x30);
        count += 1;
        cardIndex += 1;
    } while (count < specialCount);
}

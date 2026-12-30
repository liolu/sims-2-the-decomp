/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VA24 {
    virtual void f0();
    virtual void f1();
    virtual void f2(void *a);
};

extern "C" u8 gState;

/* Creates the deck of 56 cards: 5 of each pirate 0-7, 4 bottles, 8 ghosts, 4 cannons; 2 extra treasure cards in
 * network play or on October 9th. */
extern "C" void CPirateCards_BuildDeck(void *self) {
    u8 *game;
    u16 i;
    u16 v;
    s32 end;
    s32 start;
    u16 r7;

    game = (u8 *) self;
    i    = 0;
    for (v = 0; v <= 7; v++) {
        end = i + 5;
        while (i < end) {
            *(u16 *) (game + 0x250 + i * 2) = v;
            i++;
        }
    }
    end = i + 4;
    while (i < end) {
        *(u16 *) (game + 0x250 + i * 2) = 8;
        i++;
    }
    end = i + 8;
    if (i < end) {
        start = i;
        do {
            *(u16 *) (game + 0x250 + i * 2) = (u16) (i - start + 9);
            i++;
        } while (i < end);
    }
    end = i + 4;
    while (i < end) {
        *(u16 *) (game + 0x250 + i * 2) = 0x11;
        i++;
    }
    s32 *date;
    u8 cardCount;
    cardCount = 0x38;
    if (((CPirateCards *) game)->netRole != 0 ||
        ((date = (s32 *) (*(s32 *) &gState + 0x47f0), date[1] == 0xa) && (u16) date[2] == 9)) {
        end = i + 2;
        while (i < end) {
            *(u16 *) (game + 0x250 + i * 2) = 0x12;
            i++;
        }
        cardCount += 2;
    }
    for (r7 = 0; r7 < cardCount; r7++) {
        ((VA24 *) (game + 0x24))->f2((u16 *) (game + 0x250 + r7 * 2));
    }
}

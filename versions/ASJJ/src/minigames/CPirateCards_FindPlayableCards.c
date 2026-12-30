/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 *type;
    void *obj;
    u8 pad[8];
    u8 sel;
    u8 pad11[3];
} Item;

typedef struct {
    u8 pad[0x2dc];
    s32 cur;
    u8 pad2e0[0x1c];
    u8 flags[8];
} O;

void CActorSprite_SetPriority(void *, s32);

static inline void Select(Item *it, s32 on) {
    it->sel = on;
    if (it->obj != NULL) {
        CActorSprite_SetPriority(it->obj, !on);
    }
}

/* Returns 1 if hand hand holds a play: special card, three identical cards or ghost of an already fallen pirate;
 * apply = 1 selects them. */
u8 CPirateCards_FindPlayableCards(O *self, Item *hand, s32 apply) {
    u8 typeCounts[8];
    u8 found = 0;
    u8 i;
    u8 j;
    u8 k;
    u16 t;
    Item *card;

    for (i = 0; i < 8; i++) {
        typeCounts[i] = 0;
    }
    if (apply) {
        for (j = 0; j < 10; j++) {
            Select(&hand[j], 0);
        }
    }
    for (k = 0; k < 10; k++) {
        card = &hand[k];
        if (card->type == NULL) {
            continue;
        }
        t = *card->type;
        if (t == 8 || t == 0x11 || t == 0x12) {
            found = 1;
            if (apply) {
                Select(&hand[k], 1);
                self->cur = k;
            }
            break;
        }
        if (t <= 8) {
            typeCounts[t]++;
            if (typeCounts[t] >= 3) {
                if (apply) {
                    Select(card, 1);
                    self->cur = k;
                }
                found = 1;
                break;
            }
        }
        if (t >= 9 && t <= 0x10) {
            if (self->flags[t - 9] != 0) {
                if (apply) {
                    Select(&hand[k], 1);
                    self->cur = k;
                }
                found = 1;
                break;
            }
        }
    }
    return found;
}

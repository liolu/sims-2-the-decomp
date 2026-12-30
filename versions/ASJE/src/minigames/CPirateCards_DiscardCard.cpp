/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
    virtual void f2(void *a);
};

struct Item {
    u16 id;
};

struct Slot {
    Item *p;
    V *q;
    u8 pad[0xc];
};

struct Spr {
    u8 pad[0x50];
    s32 f50;
    s32 f54;
};

extern "C" {
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);
s32 CListManager_GetHead(void *);
extern GameState *gState;
extern u8 data_02117688[];

static inline void Release(V *o) {
    if (o != 0) {
        o->f1();
    }
}

/* Puts card cardIndex of hand hand on the discard pile, notifies the network (command 3) and records the round
 * winner (+0x2EF) if the hand is empty. */
void CPirateCards_DiscardCard(u8 *self, Slot *hand, s32 cardIndex, s32 flag, u8 arg5) {
    volatile s32 F[4];
    u8 c;
    u8 d;
    V *q;
    Spr *sprite;
    s32 found;
    u8 i;

    ((V *) (self + 0x58))->f2(hand[cardIndex].p);
    c = ((CPirateCards *) self)->netRole;
    if (c != 0 && ((CPirateCards *) self)->winner == 2 && arg5 != 0) {
        d = ((CPirateCards *) self)->curPlayer;
        if ((d == 0 && c == 1) || (d == 1 && c == 2)) {
            (gState->wirelessSession)[0x426] = 3;
            (gState->wirelessSession)[0x42c] = cardIndex;
        }
    }
    if (flag == 0) {
        if ((V *) ((CPirateCards *) self)->discardSprite != 0) {
            Release((V *) ((CPirateCards *) self)->discardSprite);
        }
        if (hand[cardIndex].q != 0) {
            Release(hand[cardIndex].q);
        }
        sprite = (Spr *) Mem_New(0x74, 0, 4);
        if (sprite != 0) {
            sprite = CActorSprite_CtorAlloc(sprite, 0);
        }
        ((CPirateCards *) self)->discardSprite = sprite;
        if (hand[cardIndex].p->id >= 9 && hand[cardIndex].p->id <= 0x10) {
            CActorSprite_SetPaletteSlot((Spr *) ((CPirateCards *) self)->discardSprite, 2);
        } else {
            CActorSprite_SetPaletteSlot((Spr *) ((CPirateCards *) self)->discardSprite, 1);
        }
        CActorSprite_SetResource((Spr *) ((CPirateCards *) self)->discardSprite, data_02117688 + hand[cardIndex].p->id * 8);
        CActorSprite_SetPriority((Spr *) ((CPirateCards *) self)->discardSprite, 1);
        F[0]                                                  = 0xd0000;
        F[2]                                                  = 0xd0000;
        ((Spr *) ((CPirateCards *) self)->discardSprite)->f50 = 0xd0000;
        F[1]                                                  = 0x5000;
        F[3]                                                  = 0x5000;
        ((Spr *) ((CPirateCards *) self)->discardSprite)->f54 = 0x5000;
        hand[cardIndex].p                                     = 0;
        hand[cardIndex].q                                     = 0;
    } else if (hand[cardIndex].q != 0) {
        Release(hand[cardIndex].q);
        hand[cardIndex].q = 0;
        hand[cardIndex].p = 0;
    }
    if (arg5 == 0) {
        return;
    }
    found = 0;
    for (i = 0; i < 10; i++) {
        if (hand[i].p != 0) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        ((CPirateCards *) self)->winner = ((CPirateCards *) self)->curPlayer;
        return;
    }
    if (CListManager_GetHead(self + 0x24) == 0) {
        ((CPirateCards *) self)->winner = -1;
    }
}
}

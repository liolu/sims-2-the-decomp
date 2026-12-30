/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Item {
    u16 id;
};

struct Spr {
    virtual void f0();
    virtual void f1();
    u8 pad4[0x50 - 4];
    Fx32 x;
    Fx32 y;
};

struct List {
    virtual void f0();
    virtual void f1();
    virtual void Add(Item *it);
    virtual void Remove(Item *it);
    u8 pad4[0x34 - 4];
};

struct Slot {
    Item *item;
    Spr *spr;
    s32 x;
    s32 y;
    u8 flag;
};

struct Self {
    u8 pad[0x24];
    List l24;
    List l58;
    List l8c;
    Slot a[10];
    Slot b[10];
    u8 pad250[0x2e4 - 0x250];
    s32 score;
    u8 pad2e8[0x3a4 - 0x2e8];
    Spr *spr;
};

extern "C" {
extern u8 data_021172b0[];
s32 CListManager_GetCount(List *l);
Item **CListManager_GetNodeAt(List *l, s32 i);
Item **CListManager_GetTail(List *l);
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);

/* Removes all cards of pirate id from the hands, deck and discard pile; adds 5 points to the treasure chest
 * (+0x2E4) per card. */
void CPirateCards_RemovePirateCards(Self *self, u16 id) {
    u8 i;
    Item *card;
    u8 j;
    void *sprite;
    Item *topCard;

    for (i = 0; i < 10; i++) {
        if (self->a[i].item != NULL && id == self->a[i].item->id) {
            self->l8c.Add(self->a[i].item);
            if (self->a[i].spr != NULL) {
                if (self->a[i].spr != NULL) {
                    self->a[i].spr->f1();
                }
            }
            self->a[i].item = 0;
            self->a[i].spr  = 0;
            self->a[i].flag = 0;
            self->score += 5;
        }
        if (self->b[i].item != NULL && id == self->b[i].item->id) {
            self->l8c.Add(self->b[i].item);
            if (self->b[i].spr != NULL) {
                if (self->b[i].spr != NULL) {
                    self->b[i].spr->f1();
                }
            }
            self->b[i].item = 0;
            self->b[i].spr  = 0;
            self->b[i].flag = 0;
            self->score += 5;
        }
    }
    for (j = 0; j < CListManager_GetCount(&self->l24); j++) {
        card = *CListManager_GetNodeAt(&self->l24, j);
        if (card->id == id) {
            self->score += 5;
            self->l24.Remove(card);
            self->l8c.Add(card);
            j--;
        }
    }
    for (i = 0; i < CListManager_GetCount(&self->l58); i++) {
        card = *CListManager_GetNodeAt(&self->l58, i);
        if (card->id == id) {
            self->score += 5;
            self->l58.Remove(card);
            self->l8c.Add(card);
            i--;
        }
    }
    if (self->spr != NULL) {
        if (self->spr != NULL) {
            self->spr->f1();
        }
        self->spr = 0;
    }
    if (CListManager_GetTail(&self->l58) == NULL) {
        return;
    }
    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->spr = (Spr *) sprite;
    topCard   = *CListManager_GetTail(&self->l58);
    if (topCard == NULL) {
        return;
    }
    if (topCard->id >= 9 && topCard->id <= 0x10) {
        CActorSprite_SetPaletteSlot(self->spr, 2);
    } else {
        CActorSprite_SetPaletteSlot(self->spr, 1);
    }
    CActorSprite_SetResource(self->spr, data_021172b0 + topCard->id * 8);
    CActorSprite_SetPriority(self->spr, 1);
    self->spr->x = Fx32(0xd0000);
    self->spr->y = Fx32(0x5000);
}
}

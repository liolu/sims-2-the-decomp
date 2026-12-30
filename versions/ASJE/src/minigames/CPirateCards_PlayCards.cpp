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
    u8 pad58[0xc];
    Fx32 z;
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
    u8 pad250[0x2c4 - 0x250];
    s8 sel[5];
    u8 pad2c9[3];
    s32 score[2];
    u8 pad2d4[0x2e8 - 0x2d4];
    s32 f2e8;
    u8 pad2ec[0x2f0 - 0x2ec];
    u8 state;
    u8 side;
    u8 f2f2;
    u8 pad2f3;
    u8 mode;
    u8 f2f5;
    u8 f2f6;
    u8 pad2f7[3];
    u8 f2fa;
    u8 pad2fb;
    u8 f2fc[8];
    u8 f304;
    u8 f305;
    u8 pad306[0x380 - 0x306];
    Spr *spr;
};

extern "C" {
extern u8 data_02117688[];
void CPirateCards_StartCannon(Self *o);
u8 Random_GetUpTo(s32);
void CPirateCards_RemovePirateCards(Self *o, u16 id);
void CPirateCards_StartWalkPlank(Self *o, s32 id, u32 n, u8 flag);
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);

/* Plays card sel: 0-7 pirate (3 cards or more, 10 points each), 8 bottle, 9-0x10 ghost (20 points if that pirate
 * already fell), 0x11 cannon, 0x12 treasure. */
void CPirateCards_PlayCards(Self *self, Slot *hand, u8 sel) {
    s32 playedId = -1;
    u16 id       = hand[sel].item->id;
    u8 i;
    void *sprite;

    if (id == 8) {
        playedId = id;
        self->l8c.Add(hand[sel].item);
        if (hand[sel].spr != NULL) {
            if (hand[sel].spr != NULL) {
                hand[sel].spr->f1();
            }
        }
        hand[sel].item = 0;
        hand[sel].spr  = 0;
        hand[sel].flag = 0;
        self->state    = 5;
        self->f2e8     = 10;
        self->f2f6     = 2;
        self->sel[0]   = sel;
        for (i = 1; i < 5; i++) {
            self->sel[i] = -1;
        }
    } else if (id == 0x12) {
        playedId = id;
        self->l8c.Add(hand[sel].item);
        if (hand[sel].spr != NULL) {
            if (hand[sel].spr != NULL) {
                hand[sel].spr->f1();
            }
        }
        hand[sel].item = 0;
        hand[sel].spr  = 0;
        hand[sel].flag = 0;
        self->state    = 9;
        self->f2e8     = 10;
        self->f2f6     = 2;
        self->sel[0]   = sel;
        for (i = 1; i < 5; i++) {
            self->sel[i] = -1;
        }
    } else if (id == 0x11) {
        playedId = id;
        self->l8c.Add(hand[sel].item);
        if (hand[sel].spr != NULL) {
            if (hand[sel].spr != NULL) {
                hand[sel].spr->f1();
            }
        }
        hand[sel].item = 0;
        hand[sel].spr  = 0;
        hand[sel].flag = 0;
        CPirateCards_StartCannon(self);
        self->state = 4;
        self->f2f6  = 2;
        if (self->f2fa == 0) {
            self->f2f5 = Random_GetUpTo(2);
        }
        if (self->mode == 0) {
            self->f2f5 = Random_GetUpTo(2);
        }
        self->sel[0] = sel;
        for (i = 1; i < 5; i++) {
            self->sel[i] = -1;
        }
    } else if (id <= 7) {
        u8 n = 0;
        for (i = 0; i < 5; i++) {
            self->sel[i] = -1;
        }
        for (i = 0; i < 10; i++) {
            if (hand[i].item != NULL && hand[i].flag != 0) {
                self->sel[n] = i;
                n++;
            }
        }
        if (n >= 3) {
            u16 t;
            playedId = hand[sel].item->id;
            self->score[self->side] += n * 10;
            self->f2fc[hand[sel].item->id] = 1;
            t                              = hand[sel].item->id;
            for (i = 0; i < 10; i++) {
                if (hand[i].item != NULL && hand[i].flag != 0) {
                    self->l8c.Add(hand[i].item);
                    if (hand[i].spr != NULL) {
                        if (hand[i].spr != NULL) {
                            hand[i].spr->f1();
                        }
                    }
                    hand[i].item = 0;
                    hand[i].spr  = 0;
                    hand[i].flag = 0;
                }
            }
            CPirateCards_RemovePirateCards(self, t);
            CPirateCards_StartWalkPlank(self, t, n, 0);
            self->state = 3;
            self->f2f6  = 2;
        }
    } else if (id >= 9 && id <= 0x10) {
        if (self->f2fc[id - 9] == 1) {
            playedId = id;
            self->score[self->side] += 0x14;
            self->l8c.Add(hand[sel].item);
            if (hand[sel].spr != NULL) {
                if (hand[sel].spr != NULL) {
                    hand[sel].spr->f1();
                }
            }
            hand[sel].item = 0;
            hand[sel].spr  = 0;
            hand[sel].flag = 0;
            CPirateCards_StartWalkPlank(self, id, 1, 1);
            self->state  = 3;
            self->f2f6   = 2;
            self->sel[0] = sel;
            for (i = 1; i < 5; i++) {
                self->sel[i] = -1;
            }
        }
    }
    if (playedId == -1) {
        return;
    }
    if (((self->side == 0 || self->f2f2 == 1) && self->mode == 0) || (self->side == 0 && self->mode == 1) ||
        (self->side == 1 && self->mode == 2)) {
        self->f305 = 1;
        sprite     = Mem_New(0x74, 0, 4);
        if (sprite != NULL) {
            sprite = CActorSprite_CtorAlloc(sprite, 0);
        }
        self->spr = (Spr *) sprite;
        if (playedId >= 9 && playedId <= 0x10) {
            CActorSprite_SetPaletteSlot(self->spr, 2);
        } else {
            CActorSprite_SetPaletteSlot(self->spr, 1);
        }
        CActorSprite_SetResource(self->spr, data_02117688 + playedId * 8);
        CActorSprite_SetPriority(self->spr, 1);
        self->spr->x = Fx32(0x19000);
        self->spr->y = Fx32(0x5000);
        self->spr->z = Fx32(-0x4000);
    }
}
}

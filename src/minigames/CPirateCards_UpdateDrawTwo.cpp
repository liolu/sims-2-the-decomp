/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
};

static inline Fx32 Div(s32 a, Fx32 b) {
    return Fx32(FX_Div(a, b.v));
}

struct Spr {
    virtual void f0();
    virtual void f1();
    u32 flags;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
    u8 pad58[8];
    Fx32 vx;
    Fx32 vy;
};

struct Slot {
    void *item;
    Spr *spr;
    s32 x;
    s32 y;
    u8 flag;
};

struct Self {
    u8 pad[0x24];
    u8 src[0xc0 - 0x24];
    Slot a[10];
    Slot b[10];
    u8 pad250[0x2e8 - 0x250];
    s32 time;
    u8 pad2ec[0x2f0 - 0x2ec];
    u8 f2f0;
    u8 side;
    u8 f2f2;
    u8 pad2f3;
    u8 f2f4;
    u8 pad2f5[0x384 - 0x2f5];
    Spr *spr[8];
    Slot *Slots() {
        Slot *t = a;
        if (side == 1) {
            t = b;
        }
        return t;
    }
};

extern "C" {
extern u8 data_0212f960[];
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);
void Sound_Play(s32);
u8 CPirateCards_DrawCard(Self *, void *, Slot *, s32, u8);

/* Draws two cards for the active player and animates them from the deck for 10 frames, then returns to the play
 * phase. */
void CPirateCards_UpdateDrawTwo(Self *self) {
    void *p;
    s32 y;
    s32 x;
    u8 j;
    Slot *hand;
    Slot *drawHand;
    u8 i;
    s8 freeSlots[2];
    s32 animate;

    if (self->time == 10) {
        Sound_Play(0x121);
        drawHand = self->a;
        if (self->side == 1) {
            drawHand = self->b;
        }
        freeSlots[0] = -1;
        freeSlots[1] = -1;
        for (i = 0; i < 10; i++) {
            if (drawHand[i].spr == NULL) {
                if (freeSlots[0] == -1) {
                    freeSlots[0] = i;
                } else {
                    freeSlots[1] = i;
                    break;
                }
            }
        }
        animate = 0;
        if ((self->side == 0 && self->f2f4 == 0) || (self->side == 0 && self->f2f4 == 1)) {
            hand = self->a;
            CPirateCards_DrawCard(self, self->src, hand, 1, 1);
            CPirateCards_DrawCard(self, self->src, hand, 1, 1);
            animate = 1;
        } else if (self->f2f2 == 1 || (self->side == 1 && self->f2f4 == 2)) {
            hand = self->b;
            CPirateCards_DrawCard(self, self->src, hand, 1, 1);
            CPirateCards_DrawCard(self, self->src, hand, 1, 1);
            animate = 1;
        } else if (self->side == 0 && self->f2f4 == 2) {
            hand = self->a;
            CPirateCards_DrawCard(self, self->src, hand, 0, 1);
            CPirateCards_DrawCard(self, self->src, hand, 0, 1);
        } else {
            hand = self->b;
            CPirateCards_DrawCard(self, self->src, hand, 0, 1);
            CPirateCards_DrawCard(self, self->src, hand, 0, 1);
        }
        self->spr[0] = 0;
        self->spr[1] = 0;
        if (animate) {
            for (j = 0; j < 2; j++) {
                if (freeSlots[j] != -1 && hand[freeSlots[j]].spr != NULL) {
                    hand[freeSlots[j]].spr->flags &= ~1;
                    p = Mem_New(0x74, 0, 4);
                    if (p != NULL) {
                        p = CActorSprite_CtorAlloc(p, 0);
                    }
                    self->spr[j] = (Spr *) p;
                    CActorSprite_SetPaletteSlot(self->spr[j], 5);
                    CActorSprite_SetResource(self->spr[j], data_0212f960);
                    CActorSprite_SetPriority(self->spr[j], 0);
                    x                = hand[freeSlots[j]].x;
                    y                = hand[freeSlots[j]].y;
                    self->spr[j]->x  = Fx32(0x6c000);
                    self->spr[j]->y  = Fx32(0x5000);
                    self->spr[j]->vx = Div(self->spr[j]->x.v - x, Fx32(self->time << 12));
                    self->spr[j]->vy = Div(self->spr[j]->y.v - y, Fx32(self->time << 12));
                }
            }
        }
    }
    if (self->time > 0) {
        if (self->spr[0] != NULL) {
            self->spr[0]->x -= self->spr[0]->vx;
            self->spr[0]->y -= self->spr[0]->vy;
            if (self->spr[1] != NULL) {
                self->spr[1]->x -= self->spr[1]->vx;
                self->spr[1]->y -= self->spr[1]->vy;
            }
        }
        self->time--;
        return;
    }
    hand = self->Slots();
    for (i = 0; i < 10; i++) {
        if (hand[i].spr != NULL) {
            hand[i].spr->flags |= 1;
        }
    }
    if (self->spr[0] != NULL) {
        if (self->spr[0] != NULL) {
            self->spr[0]->f1();
        }
        self->spr[0] = 0;
    }
    if (self->spr[1] != NULL) {
        if (self->spr[1] != NULL) {
            self->spr[1]->f1();
        }
        self->spr[1] = 0;
    }
    self->f2f0 = 1;
}
}

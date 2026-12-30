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
    u8 pad[0xc0];
    Slot a[10];
    Slot b[10];
    u8 pad250[0x2dc - 0x250];
    s32 cur;
    u8 pad2e0[0x2e8 - 0x2e0];
    s32 time;
    u8 pad2ec[0x2f0 - 0x2ec];
    u8 f2f0;
    u8 side;
    u8 pad2f2[0x2f9 - 0x2f2];
    u8 f2f9;
    u8 pad2fa[0x384 - 0x2fa];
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
extern u8 data_0212f820[];
void *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);
void Sound_Play(s32);

/* Animates the deal: each card flies from the deck to its place in 10 frames (sound 0x122), then goes to state 0
 * (draw). */
void CPirateCards_UpdateDeal(Self *self) {
    void *sprite;
    Slot *hand;
    u8 i;

    if (self->time == 10) {
        if (self->cur == -1) {
            self->cur = 0;
        }
        hand = self->Slots();
        if (hand[self->cur].spr != NULL) {
            sprite = Mem_New(0x74, 0, 4);
            if (sprite != NULL) {
                sprite = CActorSprite_CtorAlloc(sprite, 0);
            }
            self->spr[self->cur] = (Spr *) sprite;
            CActorSprite_SetPaletteSlot(self->spr[self->cur], 5);
            CActorSprite_SetResource(self->spr[self->cur], data_0212f820);
            if (self->f2f9 == 0) {
                CActorSprite_SetPriority(self->spr[self->cur], 0);
            } else {
                CActorSprite_SetPriority(self->spr[self->cur], 1);
            }
            s32 x                    = hand[self->cur].x;
            s32 y                    = hand[self->cur].y;
            self->spr[self->cur]->x  = Fx32(0x6c000);
            self->spr[self->cur]->y  = Fx32(0x5000);
            self->spr[self->cur]->vx = Div(self->spr[self->cur]->x.v - x, Fx32(self->time << 12));
            self->spr[self->cur]->vy = Div(self->spr[self->cur]->y.v - y, Fx32(self->time << 12));
        }
    }
    if (self->time > 0) {
        for (i = 0; i < 8; i++) {
            if (self->spr[i] != NULL) {
                self->spr[i]->x -= self->spr[i]->vx;
                self->spr[i]->y -= self->spr[i]->vy;
            }
        }
        self->time--;
        return;
    }
    if (self->cur < 8) {
        self->time = 10;
        hand       = self->Slots();
        if (self->spr[self->cur] != NULL) {
            if (self->spr[self->cur] != NULL) {
                self->spr[self->cur]->f1();
            }
            self->spr[self->cur] = 0;
        }
        if (hand[self->cur].spr != NULL) {
            hand[self->cur].spr->flags |= 1;
        }
        Sound_Play(0x122);
        self->cur++;
        return;
    }
    hand = self->Slots();
    if (hand[self->cur].spr != NULL) {
        hand[self->cur].spr->flags |= 1;
    }
    if (self->spr[self->cur] != NULL) {
        if (self->spr[self->cur] != NULL) {
            self->spr[self->cur]->f1();
        }
        self->spr[self->cur] = 0;
    }
    self->f2f0 = 0;
    self->cur  = -1;
}
}

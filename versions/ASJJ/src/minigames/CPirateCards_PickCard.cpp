/* compiler: 1.2/sp2p3 */
#include "game.h"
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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Spr {
    u8 pad[0x50];
    Fx32 x;
    Fx32 y;
};

struct Ent {
    s32 used;
    Spr *spr;
    s32 x;
    s32 y;
    u8 flag;
};

struct Self {
    u8 pad[0x2d4];
    Fx32 dx;
    Fx32 dy;
    s32 sel;
};

extern "C" {
extern StylusState *gStylus;
void CPirateCards_SelectCard(Self *self, s32 sel, s32 on, Ent *tbl);
s32 Sound_Play(s32 se);

/* Reads the stylus position into startX-curY, finds the touched 0x28 x 0x30 pixel card in hand hand, selects it
 * and records the grab offset. */
void CPirateCards_PickCard(Self *self, u16 *startX, u16 *startY, u16 *curX, u16 *curY, Ent *hand) {
    u8 i;

    *startX = gStylus->x;
    *startY = gStylus->y;
    *curX   = *startX;
    *curY   = *startY;
    for (i = 0; i < 10; i++) {
        if (hand[i].used != 0) {
            Spr *s = hand[i].spr;
            if (Fx32(*startX << 12) >= s->x && Fx32(*startY << 12) >= s->y && Fx32(*startX << 12) <= s->x + Fx32(0x28000) &&
                Fx32(*startY << 12) <= s->y + Fx32(0x30000)) {
                self->sel = i;
                CPirateCards_SelectCard(self, self->sel, 1, hand);
                Sound_Play(0x124);
            }
        }
    }
    if (self->sel != -1) {
        self->dx = Fx32(*startX << 12) - hand[self->sel].spr->x;
        self->dy = Fx32(*startY << 12) - hand[self->sel].spr->y;
    }
}
}

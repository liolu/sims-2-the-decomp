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
    void *type;
    Spr *spr;
    Fx32 x;
    Fx32 y;
    u8 flag;
};

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 trig : 1;
    u8 b3 : 1;
    u8 on : 1;
    u8 off : 1;
    u8 b6 : 2;
    u8 pad1[0x29];
    u16 x;
    u16 y;
};

struct Self {
    u8 pad[0x2d4];
    Fx32 dx;
    Fx32 dy;
    s32 sel;
    s32 f2e0;
    u8 pad2e4[0x2f0 - 0x2e4];
    u8 f2f0;
    u8 f2f1;
    u8 f2f2;
    u8 f2f3;
    u8 f2f4;
    u8 pad2f5[0x306 - 0x2f5];
    u8 f306;
    u8 f307;
    u8 s308[0x18];
    u8 s320[0x18];
};

extern "C" {
extern GameState *gState;
extern Touch *gStylus;
extern u16 data_02138d24;
extern u16 data_02138d18;
void Text_SetStringParam(u8 *, s32);
void CPirateCards_ShowMessage(Self *, s32);
void CActorSprite_SetPriority(Spr *, s32);
s32 CPirateCards_SwapCards(Self *self, s32 x, s32 y, Ent *tbl, s32 sel);
void CPirateCards_DiscardCard(Self *, Ent *, s32, s32, s32);
s32 Sound_Play(s32 se);

static inline void Finish(Self *self) {
    self->sel  = -1;
    self->f2e0 = -1;
    self->f2f0 = 6;
    if (self->f2f4 != 0) {
        return;
    }
    if (self->f2f1 == 1) {
        Text_SetStringParam(self->s308, 0);
    } else {
        Text_SetStringParam(self->s320, 0);
    }
    CPirateCards_ShowMessage(self, 0x69f);
}

static inline s32 Drop(Self *self, u16 x, u16 y, Ent *tbl, s32 sel) {
    s32 ret = 0;
    if (sel != -1) {
        if (x >= 0xd0 && x <= 0xf8 && y >= 5 && y <= 0x35) {
            CPirateCards_DiscardCard(self, tbl, sel & 0xff, 0, 1);
            ret = 1;
            Sound_Play(0x124);
        }
    }
    return ret;
}

/* Stylus discard in hand hand: dragging a card to the discard pile (x 0xD0-0xF8, y 5-0x35) ends the turn; an empty
 * hand also does. */
void CPirateCards_UpdateDiscard(Self *self, Ent *hand) {
    s32 hasCards = 0;
    u8 k;
    u32 i;

    for (k = 0; k < 10; k++) {
        if (hand[k].type != 0) {
            hasCards = 1;
            break;
        }
    }
    if (hasCards == 0) {
        if (self->f2f4 != 0) {
            (gState->wirelessSession)[0x426]        = 3;
            ((s8 *) gState->wirelessSession)[0x42c] = -1;
        }
        Finish(self);
        return;
    }
    if (gStylus->on && self->f306 == 0) {
        data_02138d24 = gStylus->x;
        data_02138d18 = gStylus->y;
        for (i = 0; i < 10; i++) {
            if (hand[i].type != 0) {
                CActorSprite_SetPriority(hand[i].spr, 1);
                if (Fx32(data_02138d24 << 12) >= hand[i].spr->x && Fx32(data_02138d18 << 12) >= hand[i].spr->y &&
                    Fx32(data_02138d24 << 12) <= hand[i].spr->x + Fx32(0x28000) &&
                    Fx32(data_02138d18 << 12) <= hand[i].spr->y + Fx32(0x30000)) {
                    self->sel = i;
                    CActorSprite_SetPriority(hand[i].spr, 0);
                }
            }
        }
        if (self->sel != -1) {
            self->dx = Fx32(data_02138d24 << 12) - hand[self->sel].spr->x;
            self->dy = Fx32(data_02138d18 << 12) - hand[self->sel].spr->y;
        }
    }
    if (gStylus->trig && self->f306 == 0 && self->sel != -1) {
        u16 x;
        u16 y;
        x                      = gStylus->x;
        data_02138d24          = x;
        y                      = gStylus->y;
        data_02138d18          = y;
        hand[self->sel].spr->x = Fx32(x << 12) - self->dx;
        hand[self->sel].spr->y = Fx32(y << 12) - self->dy;
    }
    if (gStylus->off && self->f306 == 0 && self->sel != -1) {
        if (CPirateCards_SwapCards(self, data_02138d24, data_02138d18, hand, self->sel) != 0) {
            self->sel = -1;
            return;
        }
        if (Drop(self, data_02138d24, data_02138d18, hand, self->sel) == 0) {
            hand[self->sel].spr->x = hand[self->sel].x;
            hand[self->sel].spr->y = hand[self->sel].y;
            self->sel              = -1;
        } else {
            Finish(self);
        }
    }
}
}

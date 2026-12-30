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
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

struct Obj {
    u8 pad[0x50];
    Vec2 pos;
};

struct Item {
    u16 *type;
    Obj *obj;
    Vec2 pos;
    u8 sel;
    u8 pad11[3];
};

struct Self {
    u8 pad[0x2f4];
    u8 mode;
};

extern "C" {
extern GameState *gState;
s32 Sound_Play(s32 se);
void CActorSprite_SetPriority(void *, s32);

static inline void Deselect(Item *it) {
    it->sel = 0;
    if (it->obj != NULL) {
        CActorSprite_SetPriority(it->obj, 1);
    }
}

/* In hand hand, swaps card cardIndex with the one under point (x, y); sends command 4 in network play and returns
 * 1 if swapped. */
s32 CPirateCards_SwapCards(Self *self, s32 x, s32 y, Item *hand, s32 cardIndex) {
    s32 swapped = 0;
    u8 i;
    u8 k;

    if (cardIndex != -1) {
        for (i = 0; i < 10; i++) {
            if (i != cardIndex && hand[cardIndex].obj != NULL) {
                if (Fx32(x << 12) >= hand[i].pos.x && Fx32(x << 12) <= hand[i].pos.x + Fx32(0x28000) &&
                    Fx32(y << 12) >= hand[i].pos.y && Fx32(y << 12) <= hand[i].pos.y + Fx32(0x30000)) {
                    u8 tsel;
                    u16 *ttype;
                    Obj *tobj;
                    if (self->mode != 0) {
                        (gState->wirelessSession)[0x426] = 4;
                        (gState->wirelessSession)[0x42d] = cardIndex;
                        (gState->wirelessSession)[0x42e] = i;
                    }
                    Sound_Play(0x124);
                    tsel                 = hand[i].sel;
                    ttype                = hand[i].type;
                    tobj                 = hand[i].obj;
                    hand[i].sel          = hand[cardIndex].sel;
                    hand[i].type         = hand[cardIndex].type;
                    hand[i].obj          = hand[cardIndex].obj;
                    hand[cardIndex].sel  = tsel;
                    hand[cardIndex].type = ttype;
                    hand[cardIndex].obj  = tobj;
                    for (k = 0; k < 10; k++) {
                        Deselect(&hand[k]);
                    }
                    if (hand[i].obj != NULL) {
                        hand[i].obj->pos = hand[i].pos;
                    }
                    if (hand[cardIndex].obj != NULL) {
                        hand[cardIndex].obj->pos = hand[cardIndex].pos;
                    }
                    swapped = 1;
                    break;
                }
            }
        }
    }
    return swapped;
}
}

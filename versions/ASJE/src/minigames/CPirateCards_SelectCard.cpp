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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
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

extern "C" {
void CActorSprite_SetPriority(void *, s32);

static inline void Deselect(Item *it) {
    it->sel = 0;
    if (it->obj != NULL) {
        CActorSprite_SetPriority(it->obj, 1);
    }
}

/* Selects or releases card cardIndex of hand hand; selected cards rise by 8 pixels and those of another type are
 * released. */
void CPirateCards_SelectCard(void *self, s32 cardIndex, s32 selected, Item *hand) {
    u8 k;
    u16 t;

    if (cardIndex == -1) {
        return;
    }
    if (hand[cardIndex].type == NULL) {
        return;
    }
    hand[cardIndex].sel = selected;
    if (hand[cardIndex].obj != NULL) {
        if (hand[cardIndex].sel) {
            CActorSprite_SetPriority(hand[cardIndex].obj, 0);
        } else {
            CActorSprite_SetPriority(hand[cardIndex].obj, 1);
        }
    }
    if (selected == 1) {
        for (k = 0; k < 10; k++) {
            if (k != cardIndex && hand[k].type != NULL) {
                t = *hand[cardIndex].type;
                if (t >= 8 && t <= 0x12) {
                    Deselect(&hand[k]);
                } else if (t != *hand[k].type) {
                    Deselect(&hand[k]);
                }
            }
            if (hand[k].type != NULL) {
                if (hand[k].sel) {
                    hand[k].obj->pos.x = hand[k].pos.x;
                    hand[k].obj->pos.y = hand[k].pos.y - Fx32(0x8000);
                } else {
                    hand[k].obj->pos.x = hand[k].pos.x;
                    hand[k].obj->pos.y = hand[k].pos.y;
                }
            }
        }
    } else {
        if (hand[cardIndex].type != NULL) {
            hand[cardIndex].obj->pos.x = hand[cardIndex].pos.x;
            hand[cardIndex].obj->pos.y = hand[cardIndex].pos.y;
        }
    }
}
}

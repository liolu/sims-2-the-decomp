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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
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

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 held : 1;
    u8 b3 : 1;
    u8 pressed : 1;
    u8 released : 1;
    u8 pad1[0x29];
    u16 x;
    u16 y;
};

struct Self {
    u8 pad[0x2d4];
    Fx32 dx;
    Fx32 dy;
    s32 cur;
    s32 last;
    u8 pad2e4[0x2f0 - 0x2e4];
    u8 state;
    u8 side;
    u8 pad2f2[2];
    u8 mode;
    u8 pad2f5[0x2fb - 0x2f5];
    u8 moved;
    u8 pad2fc[0x306 - 0x2fc];
    u8 busy;
    u8 pad307;
    u8 a308[0x18];
    u8 a320[0x18];
};

extern "C" {
extern Touch *gStylus;
extern u16 data_0213923c;
extern u16 data_02139240;
extern u16 data_02139248;
extern u16 data_0213924c;
u8 CPirateCards_FindPlayableCards(Self *self, Item *tbl, s32 apply);
void CPirateCards_PickCard(Self *self, u16 *px, u16 *py, u16 *qx, u16 *qy, Item *tbl);
void CPirateCards_PlayCards(Self *self, Item *tbl, u8 sel);
s32 CPirateCards_SwapCards(Self *self, s32 x, s32 y, Item *tbl, s32 sel);
void CPirateCards_DiscardCard(Self *self, Item *tbl, s32 idx, s32 flag, u8 arg5);
s32 Sound_Play(s32 se);
void CPirateCards_SelectCard(Self *self, s32 idx, s32 sel, Item *tbl);
void Text_SetStringParam(u8 *, s32);
void CPirateCards_ShowMessage(Self *self, s32);

static inline void TryPlay(Self *self, u16 x, u16 y, Item *tbl, s32 sel) {
    if (sel != -1 && x <= 0x50 && y <= 0x36) {
        CPirateCards_PlayCards(self, tbl, sel);
    }
}

static inline s32 TryDrop(Self *self, u16 x, u16 y, Item *tbl, s32 sel) {
    s32 ret = 0;
    if (sel != -1 && x >= 0xd0 && x <= 0xf8 && y >= 5 && y <= 0x35) {
        CPirateCards_DiscardCard(self, tbl, (u8) sel, 0, 1);
        ret = 1;
        Sound_Play(0x124);
    }
    return ret;
}

/* Stylus play phase in hand hand: selection, group drag, drop on the play area (x <= 0x50, y <= 0x36), swap or
 * discard. */
void CPirateCards_UpdatePlay(Self *self, Item *hand) {
    u8 i;
    s32 dx;
    s32 dy;

    if (CPirateCards_FindPlayableCards(self, hand, 0) != 0) {
        if (gStylus->pressed && self->busy == 0) {
            CPirateCards_PickCard(self, &data_02139248, &data_0213924c, &data_02139240, &data_0213923c, hand);
        }
        if (gStylus->held && self->busy == 0) {
            if (self->cur != -1) {
                u16 x                      = gStylus->x;
                data_02139248              = x;
                u16 y                      = gStylus->y;
                data_0213924c              = y;
                hand[self->cur].obj->pos.x = Fx32(x << 12) - self->dx;
                hand[self->cur].obj->pos.y = Fx32(y << 12) - self->dy;
            }
            if (self->cur != -1) {
                for (i = 0; i < 10; i++) {
                    if (hand[i].obj != NULL && hand[i].sel != 0) {
                        hand[i].obj->pos.x = hand[self->cur].obj->pos.x - hand[self->cur].pos.x + hand[i].pos.x;
                        hand[i].obj->pos.y = hand[self->cur].obj->pos.y - hand[self->cur].pos.y + hand[i].pos.y;
                    }
                }
            }
        }
        if (!gStylus->released) {
            return;
        }
        if (self->busy != 0) {
            return;
        }
        if (self->cur == -1) {
            return;
        }
        TryPlay(self, data_02139248, data_0213924c, hand, self->cur);
        CPirateCards_SwapCards(self, data_02139248, data_0213924c, hand, self->cur);
        if (!TryDrop(self, data_02139248, data_0213924c, hand, self->cur)) {
            for (i = 0; i < 10; i++) {
                if (hand[i].type != NULL) {
                    if (hand[i].sel == 0) {
                        hand[i].obj->pos.x = hand[i].pos.x;
                        hand[i].obj->pos.y = hand[i].pos.y;
                    } else {
                        hand[i].obj->pos.x = hand[i].pos.x;
                        hand[i].obj->pos.y = hand[i].pos.y - Fx32(0x8000);
                    }
                }
            }
            if (self->moved != 0 && self->cur == self->last) {
                dy = data_0213924c - data_0213923c;
                dx = data_02139248 - data_02139240;
                if (dx * dx + dy * dy < 0x10) {
                    CPirateCards_SelectCard(self, self->cur, 0, hand);
                    self->moved = 0;
                }
            } else {
                self->moved = 1;
            }
            self->last = self->cur;
            self->cur  = -1;
        } else {
            self->cur   = -1;
            self->last  = -1;
            self->state = 6;
            if (self->mode != 0) {
                return;
            }
            if (self->side == 1) {
                Text_SetStringParam(self->a308, 0);
            } else {
                Text_SetStringParam(self->a320, 0);
            }
            CPirateCards_ShowMessage(self, 0x69f);
        }
    } else {
        self->state = 2;
    }
}
}

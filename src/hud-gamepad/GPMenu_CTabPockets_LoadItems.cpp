/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct V {
    virtual void f0();
    virtual void f1();
};

struct Fx32 {
    s32 v;
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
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

struct Spr {
    u8 pad[4];
    u32 flags;
    u8 pad8[0x50 - 8];
    Vec2 pos;
};

struct Game {
    u8 pad[0x28];
    u16 ids[(0x215c - 0x28) / 2];
    s32 n;
};

struct O {
    u8 pad[0x18];
    Spr *spr[6];
    u8 pad30[0x10];
    V *items[6];
    s32 vals[6];
    s32 count;
};

extern "C" {
V *Interactable_Create(s32, s32);
s32 ObjectDef_GetObject(s32);
void CActorSprite_SetResource(Spr *, s32);
extern Game *gState;
extern Vec2 data_0213e4d0[];

/* Recreates the 6 cells of the Pockets tab from the list at State+0x28 (count at State+0x215C): object, definition
 * and icon. */
void GPMenu_CTabPockets_LoadItems(O *self) {
    s32 i;
    s32 j;
    u16 itemId;

    for (i = 0; i < self->count; i++) {
        if (self->items[i] != 0) {
            self->items[i]->f1();
        }
        self->items[i] = 0;
    }
    self->count = 0;
    for (j = 0; j < gState->n; j++) {
        itemId                   = gState->ids[j];
        self->items[self->count] = Interactable_Create(itemId, 0);
        self->vals[self->count]  = ObjectDef_GetObject(itemId);
        CActorSprite_SetResource(self->spr[self->count], self->vals[self->count]);
        self->spr[self->count]->flags |= 1;
        self->spr[self->count]->pos = data_0213e4d0[self->count];
        self->count++;
    }
    for (i = self->count; i < 6; i++) {
        self->spr[i]->flags &= ~1;
    }
}
}

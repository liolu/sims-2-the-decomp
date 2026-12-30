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
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    void Set(const Vec2 &b) {
        x = b.x;
        y = b.y;
    }
};

struct B4 {
    u8 a, b, c, d;
};

struct Item {
    u8 pad0[0xa];
    u16 idx;
    u8 pad1[0x14 - 0xc];
    u32 lo : 12;
    u32 pal : 4;
    u32 hi : 16;
    u8 pad2[0x50 - 0x18];
    Vec2 pos;
    u8 pad3[0x130 - 0x58];
    void *p130;
    u8 pad4[0x138 - 0x134];
    s32 f138;
    u8 pad5[0x14c - 0x13c];
    s32 f14c;
    s32 f150;
    u8 pad6[0x168 - 0x154];
    u8 f168;
    u8 sel;
};

struct Obj {
    u8 pad[0xcc];
    Item *a[6];
    Item *b[14];
};

extern "C" {
extern u8 *gState;
extern Vec2 data_0213ffec[];
extern s32 gScreen;

void Palette_LoadObjData(void *, s32, s32);
void Pocket_RemoveItemAt(u8 *, s32);
void Hotel_AddObjectToCurrentRoom(u8 *, B4, void *);
void Pocket_AddItem(u8 *, s32);
void Hotel_RemoveObjectFromCurrentRoom(u8 *, s32);
}

static inline void *PalAddr(s32 slot) {
    return (u8 *) 0x5000200 + gScreen * 0x400 + slot * 0x20;
}

/* Transfers an object from pocket to room (isToRoom = 1) or from room to pocket (isToRoom = 0); srcIndex = source
 * slot; shifts the lists. */
extern "C" void CPlacementMenu_MoveObject(Obj *self, s32 srcIndex, s32 isToRoom) {
    u8 *save;
    u8 *hotelData;
    s32 i;
    s32 k;
    s32 j;
    s32 m;
    Item *swapped;
    Item *it;
    B4 placement;

    save                   = gState;
    hotelData              = ((GameState *) save)->hotel;
    i                      = isToRoom ? srcIndex : ((GameState *) save)->pocketCount;
    srcIndex               = isToRoom ? *(s32 *) (hotelData + *(s32 *) (hotelData + 0x2e0) * 0x58 + 0x54) : srcIndex;
    swapped                = self->a[i];
    self->a[i]             = self->b[srcIndex];
    self->b[srcIndex]      = swapped;
    self->a[i]->sel        = !self->a[i]->sel;
    self->b[srcIndex]->sel = !self->b[srcIndex]->sel;
    if (isToRoom) {
        swapped = self->a[i];
        for (k = i; k < 5; k++) {
            s32 n           = k + 1;
            self->a[k]      = self->a[n];
            self->a[k]->idx = k;
            Palette_LoadObjData(PalAddr(k + 2), n * 0x10, 0x10);
            self->a[k]->pal = k + 1;
            self->a[k]->pos = data_0213ffec[k];
        }
        self->a[5]             = swapped;
        self->a[5]->idx        = 5;
        self->b[srcIndex]->idx = srcIndex;
        self->b[srcIndex]->pal = 7;
        Pocket_RemoveItemAt(((GameState *) save)->player, i);
        it          = self->b[srcIndex];
        placement.b = it->f14c;
        placement.c = it->f150;
        placement.a = it->f138;
        placement.d = it->f168;
        Hotel_AddObjectToCurrentRoom(hotelData, placement, it->p130);
    } else {
        swapped = self->b[srcIndex];
        for (j = srcIndex; j < 13; j = m) {
            m               = j + 1;
            self->b[j]      = self->b[m];
            self->b[j]->idx = j;
        }
        self->b[13]      = swapped;
        self->b[13]->idx = 13;
        self->b[13]->pal = 7;
        self->a[i]->idx  = i;
        Palette_LoadObjData(PalAddr(7), (i + 1) * 0x10, 0x10);
        self->a[i]->pal = i + 1;
        Pocket_AddItem(((GameState *) save)->player, self->a[i]->f138);
        Hotel_RemoveObjectFromCurrentRoom(hotelData, srcIndex);
    }
}

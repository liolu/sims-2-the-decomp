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

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

struct Info {
    virtual void f0();
    virtual void f1();
    u8 pad4[0xd - 4];
    u8 owned;
};

struct Def {
    u8 pad0[0x20];
    s32 w;
    s32 h;
    u8 pad28[8];
    s32 wall;
};

struct Thing {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[0x130 - 0xc];
    Def *def;
};

struct Place {
    u8 b0;
    u8 x;
    u8 y;
    u8 dir;
};

struct Room {
    Place places[21];
    s32 count;
};

struct Save {
    u8 pad0[0x28];
    u16 stock[0x109a];
    u8 shift_336[8];
    s32 stockCount;
    u8 pad2160[0x41f8 - 0x2160];
    Room rooms[8];
    u8 pad44b8[0x44d8 - 0x44b8];
    s32 room;
    Thing *things[22];
};

struct Icon {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 idx;
    u8 padc[0x14 - 0xc];
    u32 attr;
    u8 pad18[0x50 - 0x18];
    Vec2 pos;
    u8 pad58[0x90 - 0x58];
    u8 pad90[4];
    u32 flags94;
    u8 pad98[0x108 - 0x98];
    s32 hw;
    s32 hh;
    u8 pad110[0x12c - 0x110];
    Thing *thing;
    Def *def;
    void *anim;
    s32 id;
    u8 pad13c[0x14c - 0x13c];
    s32 x;
    s32 y;
    u8 pad154[8];
    s32 spot;
    u8 pad160[8];
    u8 dir;
    u8 stock;
    u8 pad16a[3];
    u8 used;
    u8 owned;
};

extern "C" {
extern Save *gState;
extern s32 gScreen;
extern Vec2 data_0213fc54[];

Info *Interactable_Create(s32, s32);
Thing *Mem_New(s32, s32, s32);
Thing *CActorObject_CtorFromId(Thing *, s32);
void IActorStylus_SetRegionBox(Icon *, Fx32, Fx32, Fx32, Fx32);
void *ObjectDef_GetObject(s32);
void CActorSprite_SetResource(Icon *, void *);
void CGridObject_SetSize(u8 *, s32, s32);
void CObjectButton_SnapToWall(Icon *);
}

static inline void SwapScreen() {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

static inline void SetPrio(u32 *attr, s32 n) {
    *attr = (*attr & ~0xF000) | ((n & 15) << 12);
}

/* Fills the button with an object from the pocket (6 slots) or from the room (14 slots): 3D actor, icon, size,
 * cell and direction. */
extern "C" void CObjectButton_Init(Icon *self) {
    s32 isWallObject = 0;
    Info *info;
    Thing *actor;
    Room *roomData;
    Place *placement;
    Save *save;
    u32 *attr;

    if (self->stock) {
        self->used = self->idx < gState->stockCount;
        if (self->used) {
            self->id    = gState->stock[self->idx];
            info        = Interactable_Create(self->id, 0);
            self->owned = info->owned;
            if (info) {
                info->f1();
            }
            if (self->owned) {
                SwapScreen();
                actor = Mem_New(0x214, 0, 4);
                if (actor) {
                    actor = CActorObject_CtorFromId(actor, self->id);
                }
                self->thing = actor;
                SwapScreen();
                self->thing->flags &= ~1;
                self->x    = 0;
                self->y    = 0;
                self->dir  = 0;
                self->spot = -1;
            }
        }
        IActorStylus_SetRegionBox(self, Fx32(-0x10000), Fx32(-0x10000), Fx32(0x10000), Fx32(0x10000));
        self->pos = data_0213fc54[self->idx];
    } else {
        save       = gState;
        roomData   = &save->rooms[save->room];
        self->used = self->idx < roomData->count;
        if (self->used) {
            placement   = &roomData->places[self->idx];
            self->owned = 1;
            self->thing = save->things[self->idx];
            self->x     = placement->x;
            self->y     = placement->y;
            self->dir   = placement->dir;
            self->spot  = -1;
            self->id    = self->thing->id;
            if (self->thing->def->wall == 1) {
                isWallObject = 1;
                self->spot   = placement->x;
                self->x      = placement->y;
            }
        } else {
            IActorStylus_SetRegionBox(self, Fx32(0), Fx32(0), Fx32(0), Fx32(0));
        }
    }
    if (self->used) {
        self->anim = ObjectDef_GetObject(self->id);
        attr       = &self->attr;
        *attr      = (*attr & ~0xC00) | 0x400;
        if (self->stock) {
            SetPrio(attr, self->idx + 1);
        } else {
            SetPrio(attr, 7);
        }
        CActorSprite_SetResource(self, self->anim);
    }
    if (self->used && self->owned) {
        self->def = self->thing->def;
        if (self->dir & 1) {
            CGridObject_SetSize(self->pad90, self->def->h, self->def->w);
        } else {
            CGridObject_SetSize(self->pad90, self->def->w, self->def->h);
        }
        if (isWallObject) {
            CObjectButton_SnapToWall(self);
        }
        if (!self->stock) {
            IActorStylus_SetRegionBox(self, Fx32(0), Fx32(0), Fx32(self->hw << 15), Fx32(self->hh << 15));
        }
    }
    self->flags94 &= ~1;
    if (self->stock && self->used) {
        self->flags |= 1;
    } else {
        self->flags &= ~1;
    }
}

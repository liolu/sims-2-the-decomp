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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
};

struct Spr {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x50 - 0x8];
    Fx32 x;
    Fx32 y;
};

struct Ent {
    Spr *obj;
    Fx32 angle;
    Fx32 radius;
    Fx32 speed;
    Fx32 f10;
    Fx32 scale;
    u8 used;
    u8 held;
    u16 id;
};

struct Obj {
    u8 pad0[0x24];
    u8 touch;
    u8 pad25;
    u16 sel;
    Ent ent[10];
};

struct Item {
    u8 id;
    u8 pad1[3];
};

struct Page {
    Item item[21];
    s32 cnt;
};

struct Inv {
    Page page[8];

    bool Has(u8 id) {
        for (s32 i = 0; i < 6; i++) {
            for (s32 j = 0; j < page[i].cnt; j++) {
                if (page[i].item[j].id == id) {
                    return true;
                }
            }
        }
        return false;
    }
};

struct Quest {
    u8 pad0[0x3c];
    u16 f3c;
};

struct Board {
    u8 pad[4];
};

struct Save {
    u8 pad0[0x2164];
    s32 f215c;
    u8 pad2160[0x21dc - 0x2160];
    Board board;
    u8 pad21e0[0x41f8 - 0x21e0];
    Inv inv;
};

extern "C" {
extern s16 gSinTable[];
extern Save *gState;
extern u16 data_ov017_0214bfc8[];
extern u8 data_ov017_0214c038[][8];
s32 Npc_HasQuest(Board *, s32, s32);
Quest *Npc_FindQuest(Board *, s32, s32);
s32 Random_GetRange(s32, s32);
s32 State_GetFlag(Save *, s32);
void *Mem_New(u32, s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_AssignPalette(Spr *, u16 *);
void CActorSprite_SetResource(Spr *, u8 *);
void CActorSprite_SetPriority(Spr *, s32);
}

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(gSinTable[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(gSinTable[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

static inline Spr *NewSpr() {
    void *p = Mem_New(0x74, 0, 4);
    if (p != 0) {
        p = CActorSprite_CtorAlloc(p, 0);
    }
    return (Spr *) p;
}

static inline s32 RandomItem() {
    s32 id;
    if (State_GetFlag(gState, 0x20) && gState->f215c < 6) {
        id = Random_GetRange(0x186, 0x1a0);
    } else {
        id = Random_GetRange(0x186, 0x19f);
    }
    if (id == 0x19b) {
        if (!gState->inv.Has(0x64)) {
            id = 0x194;
        }
    }
    return id;
}

static inline void SetJunk(Obj *o, u8 i) {
    u8 r = Random_GetRange(1, 3);
    switch (r) {
        case 1:
            o->ent[i].id = 0x186;
            break;
        case 2:
            o->ent[i].id = 0x187;
            break;
        case 3:
            o->ent[i].id = 0x188;
            break;
        default:
            o->ent[i].id = 0x186;
            break;
    }
}

/* Creates an object in a free slot out of 10: dust 0x186 to 0x188 90% of the time, otherwise a random object;
 * quests 0x86C (mouse) and 0x864 (lost item) change the odds. */
extern "C" void CVacuumMGMenu_SpawnObject(Obj *self) {
    u8 i;
    u8 roll;

    for (i = 0; i < 10; i++) {
        if (self->ent[i].used) {
            continue;
        }
        if (Npc_HasQuest(&gState->board, 0x86c, -1)) {
            roll = Random_GetRange(0, 100);
            if (roll < 70) {
                self->ent[i].id = 0x18a;
            } else {
                SetJunk(self, i);
            }
        } else if (Npc_HasQuest(&gState->board, 0x864, -1)) {
            roll = Random_GetRange(0, 100);
            if (roll < 60) {
                self->ent[i].id = Npc_FindQuest(&gState->board, 0x864, -1)->f3c + 0x187;
            } else if (roll < 70) {
                self->ent[i].id = RandomItem();
            } else {
                SetJunk(self, i);
            }
        } else {
            roll = Random_GetRange(0, 100);
            if (roll < 10) {
                self->ent[i].id = RandomItem();
            } else {
                SetJunk(self, i);
            }
        }
        self->ent[i].obj = NewSpr();
        CActorSprite_AssignPalette(self->ent[i].obj, &data_ov017_0214bfc8[self->ent[i].id - 0x186]);
        CActorSprite_SetResource(self->ent[i].obj, data_ov017_0214c038[self->ent[i].id - 0x186]);
        self->ent[i].obj->flags |= 0x10;
        self->ent[i].angle  = Fx32(Random_GetRange(0, 360) << 12);
        self->ent[i].radius = Fx32(0x3c000);
        self->ent[i].speed  = Fx32(Random_GetRange(10, 50) << 12) / Fx32(0xa000);
        self->ent[i].scale  = Fx32(0x1000);
        self->ent[i].f10    = Fx32(Random_GetRange(1, 4) << 12) / Fx32(0xa000);
        self->ent[i].obj->x = Cos(self->ent[i].angle * Fx32(0x47)) * self->ent[i].radius + Fx32(0x80000);
        self->ent[i].obj->y = Sin(self->ent[i].angle * Fx32(0x47)) * self->ent[i].radius + Fx32(0x53000);
        self->ent[i].used   = 1;
        self->ent[i].held   = 0;
        CActorSprite_SetPriority(self->ent[i].obj, 3);
        return;
    }
}

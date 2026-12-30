/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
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
    bool operator>(const Fx32 &b) const {
        return v > b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(s32 ax, s32 ay, s32 az) :
        x(ax),
        y(ay),
        z(az) {}
    void Set(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3(const Vec3 &b) {
        Set(b.x, b.y, b.z);
    }
    Vec3 &operator=(const Vec3 &b) {
        Set(b.x, b.y, b.z);
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x.v - b.x.v, (y - b.y).v, (z - b.z).v);
    }
};

struct Ent {
    u8 pad[0x78];
    Vec3 pos;
};

struct VObj {
    virtual void f0();
    virtual void f1();
};

struct Item {
    Ent *ent;
    s32 state;
    s32 timer;
    Fx32 xc;
    VObj *obj;
};

struct Node {
    Item *item;
    Node *next;
    Node *prev;
};

struct List {
    virtual void f0();
    virtual void f1();
    virtual void Add(Item *);
    virtual void Remove(Item *);
    u8 pad[0x30];
};

struct Slot {
    Ent *ent;
    Fx32 dist;
    Fx32 pos;
    u8 next;
};

struct NearList {
    Slot slots[32];
    u8 count;
    u8 head;
    u8 cur;
};

struct Ctx {
    u8 pad[0x6c];
    s32 mode;
};

struct World {
    u8 pad[0xf8];
    Ent *player;
};

struct Pad {
    u16 held;
    u16 trg;
};

struct Obj {
    u8 pad0[0xc];
    Ctx *ctx;
    u8 pad10[0x84];
    NearList near;
    List list;
    List list2;
    Item *cur;
    Item *prev;
    Item *x308;
    Item *x30c;
    u8 x310;
    u8 dirty;
    u8 pad312[0xa];
    u8 x31c;
};

extern "C" {
extern s32 gScreen;
extern World *gWorld;
extern Pad *gPad;
Node *CListManager_GetHead(List *);
Fx32 Vec3_LengthSqShifted(const Vec3 *v, s32 sh);
void Mem_Delete(void *);
void World_ListTargetsByAngle(World *, Ent *, Fx32, NearList *);
void World_ListActorsByDistance(World *, Ent *, Fx32, NearList *, s32, s32);
Item *GPMenu_CTabInteract_FindNextTarget(Obj *, Node *);
void GPMenu_CTabInteract_RebuildTargets(Obj *);
void GPMenu_CTabInteract_LayoutTargets(Obj *);
void GPMenu_CTabInteract_UpdateCarousel(Obj *);
}

/* Switches the current engine (0 or 1). */
static inline void Flip() {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

/* Looks for nearby objects (18 units) when the player moves or when needed, removes the targets that are too far
 * and updates the strip. */
extern "C" void GPMenu_CTabInteract_UpdateTargets(Obj *self) {
    s32 needsScan = self->x31c == 0;
    if (needsScan) {
        needsScan = self->ctx->mode == 0;
    }
    if (needsScan) {
        u16 keys  = gPad->trg;
        needsScan = (keys & 0x40) ? 1 : 0;
        if (!needsScan) {
            needsScan = (keys & 0x80) ? 1 : 0;
        }
        if (!needsScan) {
            needsScan = (keys & 0x20) ? 1 : 0;
        }
        if (!needsScan) {
            needsScan = (keys & 0x10) ? 1 : 0;
        }
    }
    if (needsScan || self->dirty != 0) {
        Flip();
        World_ListTargetsByAngle(gWorld, gWorld->player, Fx32(0x12000), &self->near);
        Flip();
    } else {
        Flip();
        World_ListActorsByDistance(gWorld, gWorld->player, Fx32(0x12000), &self->near, -1, -1);
        Flip();
    }
    self->prev = self->cur;
    self->x310 = 0;
    if (self->ctx->mode != 1) {
        Vec3 pos = gWorld->player->pos;
        Node *n;
        for (n = CListManager_GetHead(&self->list); n != 0; n = n->next) {
            Item *entry = n->item;
            Vec3 delta;
            Fx32 distanceSq = Vec3_LengthSqShifted(&(delta = entry->ent->pos - pos), 1);
            if (entry->state == 1 && distanceSq > Fx32(0xc8000)) {
                entry->state = 2;
                entry->timer = 6;
                if (entry == self->cur) {
                    self->cur = GPMenu_CTabInteract_FindNextTarget(self, n);
                }
            }
            if (entry->timer != 0) {
                entry->timer--;
                if (entry->timer == 0) {
                    if (entry->state == 2) {
                        Node *prev = n->prev;
                        self->list.Remove(entry);
                        if (entry != 0) {
                            VObj *o = entry->obj;
                            if (o != 0) {
                                if (o != 0) {
                                    o->f1();
                                }
                            }
                            Mem_Delete(entry);
                        }
                        n = prev;
                        if (n == 0) {
                            n = CListManager_GetHead(&self->list);
                        }
                        if (n == 0) {
                            break;
                        }
                    } else {
                        entry->state = 1;
                    }
                }
            }
        }
    }
    if (needsScan || self->dirty != 0) {
        GPMenu_CTabInteract_RebuildTargets(self);
    }
    self->dirty = 0;
    GPMenu_CTabInteract_LayoutTargets(self);
    GPMenu_CTabInteract_UpdateCarousel(self);
}

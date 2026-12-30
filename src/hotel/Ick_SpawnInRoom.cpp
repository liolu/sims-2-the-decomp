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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Thing {
    virtual void f0();
    virtual void f1();
    u8 pad[0x78 - 4];
    Vec3 pos;
    u8 pad2[0xdc - 0x84];
    u8 dirty;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Hit {
    u8 pad[0x24];
    u8 f24[4];
};

struct QueryV {
    virtual s32 f0(void *);
};

struct Query {
    void *vt;
    Vec3 pos;
    s16 f10;
    u8 f12;
    s8 f13;
    u8 f14;
    u8 f15;
    u8 f16;
    Fx32 range;
};

struct World;

struct Pair {
    u8 id;
    u8 used;
};

struct Slot {
    s32 f0;
    s32 id;
    u8 pad8[8];
    s32 state;
    u8 pad14[6];
    u8 kind;
    u8 pad1b[0x2c - 0x1b];
};

struct Slots {
    Slot arr[57];
};

struct G {
    u8 pad[0x21dc];
    Slots slots;
};

extern "C" {
extern G *gState;
extern World *gWorld;
s32 Random_Chance(s32);
void Ick_Add(Pair *, s32, s32);
s32 World_GetZoneCount(World *, s32);
s32 Random_GetRange(s32, s32);
void *World_GetZone(World *, s32, u8);
void Zone_GetRandomPoint(void *, Vec3 *);
void *Mem_New(s32, s32, s32);
Thing *CActorObject_CtorFromId(void *, s32);
void World_PlaceOnGround(World *, Thing *);
Hit *World_FindNearestActor(World *, Thing *, s32, s32, Fx32, s32, s32);
void CShapeSphere_Ctor(Query *);
void *CObjBgCollision_GetMainShape(void *);

/* On entering room roomId, creates its dirt piles (object 0x101) at free spots; a character in mood 4 has a 5 %
 * chance of adding one. */
void Ick_SpawnInRoom(Pair *piles, s32 roomId) {
    u8 i;
    u8 k;
    s32 zoneCount;
    u32 last;

    for (i = 0; i < 57; i++) {
        Slot *s   = &gState->slots.arr[i];
        s32 state = s->state;
        if (s->kind == 4 && (state == 1 || state == 2 || state == 3 || state == 5 || state == 10)) {
            if (Random_Chance(5) != 0) {
                Ick_Add(piles, gState->slots.arr[i].id, 1);
            }
        }
    }
    zoneCount = World_GetZoneCount(gWorld, 0xb);
    if (zoneCount <= 0) {
        return;
    }
    last = zoneCount - 1;
    for (k = 0; k < 30; k++) {
        if (piles[k].used != 0 && roomId == piles[k].id) {
            Vec3 spot;
            void *zone;
            s32 tries;
            Thing *puddle;
            s32 placed;

            zone     = World_GetZone(gWorld, 0xb, Random_GetRange(0, last));
            spot.x.v = 0;
            spot.y.v = 0;
            spot.z.v = 0;
            puddle   = (Thing *) Mem_New(0x214, 3, 4);
            if (puddle != 0) {
                puddle = CActorObject_CtorFromId(puddle, 0x101);
            }
            placed = 0;
            for (tries = 5; tries > 0; tries--) {
                Hit *hit;
                Zone_GetRandomPoint(zone, &spot);
                puddle->SetPos(spot);
                World_PlaceOnGround(gWorld, puddle);
                hit = World_FindNearestActor(gWorld, puddle, -1, -1, 0x384000, -1, 1);
                if (hit != 0) {
                    Query probe;
                    void *r;
                    CShapeSphere_Ctor(&probe);
                    probe.pos   = spot;
                    probe.f14   = 0;
                    probe.f12   = 1;
                    probe.range = 0x4000;
                    r           = CObjBgCollision_GetMainShape(hit->f24);
                    if (r != 0 && ((QueryV *) &probe)->f0(r) == 0) {
                        placed = 1;
                        break;
                    }
                } else {
                    placed = 1;
                    break;
                }
            }
            if (tries == 0 && placed == 0) {
                if (puddle != 0) {
                    puddle->f1();
                }
            }
        }
    }
}
}

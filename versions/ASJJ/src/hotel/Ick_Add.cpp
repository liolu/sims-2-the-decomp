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
    u8 pad[0x78];
    Vec3 pos;
    u8 pad2[0xdc - 0x84];
    u8 dirty;
};

struct World {
    u8 pad[0xf4];
    s32 id;
};

struct Pair {
    u8 id;
    u8 used;
};

extern "C" {
void *Mem_New(s32, s32, s32);
Thing *CActorObject_CtorFromId(void *, s32);
void Screen_PushCurrent(s32);
void Screen_PopCurrent(void);
s32 World_GetZoneCount(World *, s32);
s32 Random_GetRange(s32, s32);
void *World_GetZone(World *, s32, u8);
void Zone_GetRandomPoint(void *, Vec3 *);
extern World *gWorld;

/* Adds amount dirt piles in room roomId; if the player is there, also creates object 0x101 at a random spot. */
void Ick_Add(Pair *piles, s32 roomId, s32 amount) {
    u8 i;
    for (i = 0; i < 30; i++) {
        if (piles[i].used == 0) {
            piles[i].id   = roomId;
            piles[i].used = 1;
            amount--;
            if (roomId == gWorld->id) {
                s32 zoneCount;
                Screen_PushCurrent(0);
                zoneCount = World_GetZoneCount(gWorld, 0xb);
                if (zoneCount > 0) {
                    Vec3 spot;
                    Thing *puddle;
                    void *zone = World_GetZone(gWorld, 0xb, Random_GetRange(0, zoneCount - 1));
                    spot.x.v   = 0;
                    spot.y.v   = 0;
                    spot.z.v   = 0;
                    Zone_GetRandomPoint(zone, &spot);
                    puddle = (Thing *) Mem_New(0x214, 3, 4);
                    if (puddle != 0) {
                        puddle = CActorObject_CtorFromId(puddle, 0x101);
                    }
                    if (spot != puddle->pos) {
                        puddle->pos   = spot;
                        puddle->dirty = 1;
                    }
                }
                Screen_PopCurrent();
            }
            if (amount <= 0) {
                return;
            }
        }
    }
}
}

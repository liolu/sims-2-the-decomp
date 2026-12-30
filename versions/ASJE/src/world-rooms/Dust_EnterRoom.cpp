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

struct Spot {
    Fx32 x, y;
};

struct G {
    u8 pad[0x41f8];
    u8 f41f8[0x480c - 0x41f8];
    s32 now;
};

struct Room {
    s32 cur;
    s32 prev;
    u8 c[0x24];
    s32 t[0x21];
    s32 last;
};

extern "C" {
extern G *gState;
extern s32 gWorld;
extern u8 gDustRooms[];
s32 Hotel_IsRoomBuilt(void *, s32);
s32 World_GetZoneCount(s32, s32);
s32 Random_GetRange(s32, s32);
Spot *World_GetZone(s32, s32, u8);
void Zone_GetRandomPoint(void *, Vec3 *);
void *Mem_New(s32, s32, s32);
Thing *CActorObject_CtorFromId(void *, s32);
void World_PlaceOnGround(s32, Thing *);

static inline s32 Abs(s32 v) {
    if (v < 0) {
        s32 m = -1;
        v     = v * m;
    }
    return v;
}

/* On entering room id: every 300 seconds adds a pile to the room cleaned longest ago, then places the room's dust
 * piles (object 0x100). */
void Dust_EnterRoom(Room *dust, s32 id) {
    s32 longest;
    s32 oldest;
    s32 now;
    s32 zoneCount;
    s32 age;
    u8 i;
    u8 k;

    dust->prev = dust->cur;
    dust->cur  = id;
    now        = gState->now;
    if (Abs((s32) ((s64) dust->last - now)) >= 300) {
        longest = 0;
        oldest  = 0;
        for (i = 0; i < 0x21; i++) {
            if (gDustRooms[i] != 0 && i != dust->prev) {
                age = Abs(now - dust->t[i]);
                if (age > longest) {
                    longest = age;
                    oldest  = i;
                }
            }
        }
        if (gDustRooms[oldest] != 0 && Hotel_IsRoomBuilt(gState->f41f8, oldest) != 0) {
            dust->c[oldest]++;
            if (dust->c[oldest] > 9) {
                dust->c[oldest] = 9;
            }
        }
        dust->t[oldest] = now;
        dust->last      = now;
    }
    zoneCount = World_GetZoneCount(gWorld, 1);
    if (zoneCount <= 0) {
        return;
    }
    for (k = 0; k < dust->c[dust->cur]; k++) {
        Vec3 point;
        Thing *pile;
        Spot *zone = World_GetZone(gWorld, 1, Random_GetRange(0, zoneCount - 1));
        point.x.v  = 0;
        point.y.v  = 0;
        point.z.v  = 0;
        Zone_GetRandomPoint(zone, &point);
        point.y = zone->y;
        pile    = (Thing *) Mem_New(0x214, 3, 4);
        if (pile != 0) {
            pile = CActorObject_CtorFromId(pile, 0x100);
        }
        if (point != pile->pos) {
            pile->pos   = point;
            pile->dirty = 1;
        }
        World_PlaceOnGround(gWorld, pile);
    }
}
}

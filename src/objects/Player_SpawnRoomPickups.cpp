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

struct Ent {
    Vec3 pos;
    u8 c;
    u8 d;
    u8 pad[2];
};

struct Grp {
    Ent ent[15];
    s32 count;
    s32 time;
    u8 valid;
};

struct Mgr {
    u8 pad[0x70];
    Grp grp[1];
};

struct Mgr2 {
    u8 pad[0x20ec];
    Thing *things[15];
};

struct G {
    u8 pad[0x480c];
    s32 now;
};

extern "C" {
extern G *gState;
extern s32 gWorld;
s32 World_GetZoneCount(s32, s32);
s32 Random_Chance(s32);
void *World_GetZone(s32, s32, u8);
void Zone_GetRandomPoint(void *, Ent *);
void *Mem_New(s32, s32, s32);
Thing *CActorObject_CtorFromId(void *, s32);
void World_PlaceOnGround(s32, Thing *);

/* Creates the nuclear rods (0x17) and canteens (0x19) of room roomIndex in zones of type 0x0F; a new draw is made
 * after one hour, 15 objects at most. */
void Player_SpawnRoomPickups(Mgr *player, s32 roomIndex) {
    Grp *pickups = &player->grp[roomIndex];
    s32 zoneCount;
    s32 i;
    s32 k;
    Ent *pickup;
    if (pickups->valid == 0 || (s64) gState->now - pickups->time > 0xe10) {
        pickups->valid = 1;
        pickups->time  = gState->now;
        pickups->count = 0;
        zoneCount      = World_GetZoneCount(gWorld, 0xf);
        for (i = 0; i < zoneCount; i++) {
            if (Random_Chance(0x43) != 0) {
                void *zone = World_GetZone(gWorld, 0xf, i);
                pickup     = &pickups->ent[pickups->count];
                Zone_GetRandomPoint(zone, pickup);
                pickup->d = 0;
                pickup->c = Random_Chance(0x32) != 0;
                pickups->count++;
            }
        }
    }
    for (i = 0; i < 15; i++) {
        ((Mgr2 *) player)->things[i] = 0;
    }
    for (k = 0; k < pickups->count; k++) {
        pickup = &pickups->ent[k];
        if (pickup->d == 0) {
            Thing *item = (Thing *) Mem_New(0x214, 0, 4);
            if (item != 0) {
                item = CActorObject_CtorFromId(item, pickup->c ? 0x19 : 0x17);
            }
            ((Mgr2 *) player)->things[k] = item;
            item                         = ((Mgr2 *) player)->things[k];
            if (pickup->pos != item->pos) {
                item->pos   = pickup->pos;
                item->dirty = 1;
            }
            World_PlaceOnGround(gWorld, ((Mgr2 *) player)->things[k]);
        }
    }
}
}

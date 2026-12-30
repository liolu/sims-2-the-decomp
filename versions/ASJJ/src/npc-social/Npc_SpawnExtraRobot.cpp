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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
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
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Spot {
    Vec3 pos;
};

struct Slot {
    u8 pad[0x24];
    Thing *thing;
    u8 pad28[4];
};

struct O {
    Slot slots[57];
};

struct World {
    u8 pad[0xf4];
    s32 id;
    Thing *player;
};

struct G {
    u8 pad[0x47b0];
    s32 visitors;
};

struct Msg46 {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 pad21[3];
};

extern "C" {
extern World *gWorld;
extern G *gState;
s32 World_GetZoneCount(World *, s32);
Spot *World_GetZone(World *, s32, u8);
void Zone_GetRandomPoint(Spot *, Vec3 *);
Fx32 Vec3_LengthSq(const Vec3 &);
Thing *World_CreateNpc(World *, u16);
void CFadeControllerParams_Ctor(void *);
void Actor_PushController(void *, s32, void *, void *);
void Actor_PlayAnim(void *, s32, s32, s32, s32);
void ControllerParams_Dtor(void *);
void World_PlaceOnGround(World *, Thing *);

/* In room 0x13, if State+0x47B0 is 1 or 2 and no robot (NPC 0x24 to 0x28) is present, creates NPC 0x28 at the
 * farthest point; resets the counter elsewhere. */
void Npc_SpawnExtraRobot(O *table) {
    if (gWorld->id == 0x13) {
        s32 bossCount = gState->visitors;
        Thing *robot36;
        Thing *robot37;
        Thing *robot38;
        Thing *robot39;
        Spot *spot;
        Spot *otherSpot;
        Thing *t;

        if (bossCount <= 0) {
            return;
        }
        if (bossCount >= 3) {
            return;
        }
        robot36 = table->slots[36].thing;
        robot37 = table->slots[37].thing;
        robot38 = table->slots[38].thing;
        robot39 = table->slots[39].thing;
        if (robot36 != 0) {
            return;
        }
        if (robot37 != 0) {
            return;
        }
        if (robot38 != 0) {
            return;
        }
        if (robot39 != 0) {
            return;
        }
        if (table->slots[40].thing != 0) {
            return;
        }
        if (World_GetZoneCount(gWorld, 6) <= 0) {
            return;
        }
        spot            = World_GetZone(gWorld, 6, 0);
        otherSpot       = World_GetZone(gWorld, 6, 1);
        Vec3 delta      = gWorld->player->pos - spot->pos;
        Vec3 otherDelta = gWorld->player->pos - otherSpot->pos;
        if (Vec3_LengthSq(delta) < Vec3_LengthSq(otherDelta)) {
            spot = otherSpot;
        }
        Vec3 spawnPos;
        spawnPos.x.v = 0;
        spawnPos.y.v = 0;
        spawnPos.z.v = 0;
        t            = World_CreateNpc(gWorld, 0x28);
        if (t != 0) {
            Msg46 fadeParams;
            CFadeControllerParams_Ctor(&fadeParams);
            fadeParams.f1c = 0x1e;
            fadeParams.f20 = 1;
            Actor_PushController(t, 0x46, &fadeParams, 0);
            Actor_PlayAnim(t, 0, 1, 1, 0);
            ControllerParams_Dtor(&fadeParams);
        }
        Zone_GetRandomPoint(spot, &spawnPos);
        t->SetPos(spawnPos);
        World_PlaceOnGround(gWorld, t);
    } else {
        gState->visitors = 0;
    }
}
}

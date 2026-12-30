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
    u8 pad84[0xdc - 0x84];
    u8 dirty;
    u8 paddd[0x14c - 0xdd];
    u8 anim[0xc8];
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

struct World {
    u8 pad[0xf4];
    s32 id;
    Thing *player;
};

struct Game {
    u8 pad0[0x50];
    u8 f50;
    u8 pad51[0x2454 - 0x51];
    s32 f2454;
    u8 pad2458[0x28cc - 0x2458];
    s32 f28cc;
    u8 pad28d0[0x47a8 - 0x28d0];
    s32 visitors;
    u8 pad47ac[0x4818 - 0x47ac];
    u32 flags;
};

struct Msg3 {
    u8 base[0x30];
    u16 f30;
    u8 f32;
    u8 f33;
    u8 f34;
    u8 f35;
    u8 f36;
    u8 f37;
    u8 f38;
    u8 f39;
    u8 f3a;
};

struct Msg22 {
    u8 base[0x10];
    u16 f10[2];
    s32 f14[2];
    u16 f1c;
    u8 f1e;
    s32 f20;
};

struct Msg23 {
    u8 base[0x10];
    u8 f10;
    u16 f12;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 f17;
};

struct Msg46 {
    u8 base[0x1c];
    s32 f1c;
    u8 f20;
    u8 pad21[3];
};

struct Msg8 {
    u8 base[0x1c];
    u16 f1c;
    u8 pad1e[0x30 - 0x1e];
    u16 f30;
    u16 f32;
    u8 pad34[0x48 - 0x34];
};

extern "C" {
extern World *gWorld;
extern s32 gGame;
s32 World_GetZoneCount(World *, s32);
Spot *World_GetZone(World *, s32, u8);
void Zone_GetRandomPoint(Spot *, Vec3 *);
Fx32 Vec3_LengthSq(const Vec3 &);
Thing *World_CreateNpc(World *, s32);
void CAnimationControllerParams_Ctor(void *);
void CAttachObjectControllerParams_Ctor(void *);
void CAttachedObjAnimControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void CFadeControllerParams_Ctor(void *);
s32 Actor_PushController(Thing *, s32, void *, s32);
void Actor_AddController(Thing *, s32, void *, s32);
void Actor_PlayAnim(Thing *, s32, s32, s32, u8);
void ModelAnim_SetLastFrame(void *);
void ModelAnim_Freeze(void *);
void ControllerParams_Dtor(void *);
void World_PlaceOnGround(World *, Thing *);
void Music_StopAll(void);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);

/* Counts a defeat of boss 0x28 (State+0x47A8): the first two spawn the 4 robots 0x24 to 0x27, the third sets flag
 * 0x2F and starts the video then the credits. */
void State_AdvanceRobotBossFight(Game *state) {
    state->visitors++;
    if (state->visitors < 3) {
        Spot *spawnZone;
        Spot *otherZone;
        if (World_GetZoneCount(gWorld, 6) <= 0) {
            return;
        }
        spawnZone     = World_GetZone(gWorld, 6, 0);
        otherZone     = World_GetZone(gWorld, 6, 1);
        Vec3 toFirst  = gWorld->player->pos - spawnZone->pos;
        Vec3 toSecond = gWorld->player->pos - otherZone->pos;
        if (Vec3_LengthSq(toFirst) < Vec3_LengthSq(toSecond)) {
            spawnZone = otherZone;
        }
        Vec3 v;
        v.x.v = 0;
        v.y.v = 0;
        v.z.v = 0;
        for (u8 i = 0; i < 4; i++) {
            Msg3 m3;
            Msg22 m22;
            Msg23 m23;
            Msg46 m46;
            Msg8 m8;
            s32 act;
            Thing *robot = World_CreateNpc(gWorld, i + 0x24);
            Zone_GetRandomPoint(spawnZone, &v);
            robot->SetPos(v);
            World_PlaceOnGround(gWorld, robot);
            CAnimationControllerParams_Ctor(&m3);
            CAttachObjectControllerParams_Ctor(&m22);
            CAttachedObjAnimControllerParams_Ctor(&m23);
            m3.f33 = 0;
            m3.f30 = 0x7d;
            m3.f37 = 1;
            m3.f39 = 1;
            Actor_PushController(robot, 3, &m3, 0);
            Actor_PushController(robot, 0x22, &m22, 0);
            m3.f30 = 0x7e;
            Actor_PushController(robot, 3, &m3, 0);
            m23.f12 = 0xc9;
            m23.f14 = 1;
            Actor_PushController(robot, 0x23, &m23, 0);
            m22.f10[0] = 0x11b;
            m22.f1c    = 0x7d;
            Actor_PushController(robot, 0x22, &m22, 0);
            CWaitForControllerParams_Ctor(&m8);
            m8.f30 = 0x135;
            m8.f1c = i * 0x1e + 1;
            act    = Actor_PushController(robot, 8, &m8, 0);
            Actor_PlayAnim(robot, 0x7e, 0, 1, 1);
            ModelAnim_SetLastFrame(robot->anim);
            ModelAnim_Freeze(robot->anim);
            CFadeControllerParams_Ctor(&m46);
            m46.f1c = m8.f1c;
            m46.f20 = 1;
            Actor_AddController(robot, 0x46, &m46, act);
            ControllerParams_Dtor(&m46);
            ControllerParams_Dtor(&m8);
            ControllerParams_Dtor(&m23);
            ControllerParams_Dtor(&m22);
            ControllerParams_Dtor(&m3);
        }
    } else {
        state->flags |= 0x8000;
        state->f2454 = 3;
        state->f28cc = 0xb;
        state->f50   = gWorld->id;
        Music_StopAll();
        Game_OpenMenu(gGame, 0x26, 0, 0x2e, 0x31, 1);
        Game_OpenMenu(gGame, 0x2e, 1, 0, 0, 0);
    }
}
}

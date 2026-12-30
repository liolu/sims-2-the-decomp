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
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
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

struct Rot {
    Fx32 x, y, z;
    Rot() {}
    Rot &operator=(const Rot &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    bool operator==(const Rot &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Cam;

extern "C" {
void Camera_OnStateChange(Cam *);
void Camera_Update(Cam *);
}

struct Cam {
    Vec3 pos;
    Rot rot;
    u8 pad18[0x64 - 0x18];
    u8 dirty;
    u8 pad65[0x264 - 0x65];
    s32 state;
    s32 prev;

    void SetRot(const Rot &r) {
        if (!(r == rot)) {
            rot   = r;
            dirty = 1;
        }
    }
    void SetState(s32 s) {
        prev  = state;
        state = s;
        Camera_OnStateChange(this);
    }
};

struct Actor {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x210 - 8];
    u8 alpha;
};

struct World {
    u8 pad0[0xf8];
    Actor *player;
    void *fc;
};

struct CamMove {
    u8 pad0[0x5c];
    s32 state;
    s32 f60;
    s32 f64;
    u8 pad68[0x6c - 0x68];
    s32 mode;
    s32 pos0[3];
    s32 dpos[3];
    s32 rot0[3];
    s32 drot[3];
};

extern "C" {
extern World *gWorld;
extern Cam gCamera;
void CScene_PlaceAtEntrance(void *, Actor *, s32);
void World_PlaceOnGround(World *, Actor *);
s32 *Camera_GetPosition(void *);
s32 *Camera_GetRotation(void *);
void Vec3_Copy(void *, const void *);
void Rot3_Copy(void *, const void *);
void Vec3_Subtract(void *, const void *, const void *);
void Rot3_Sub(void *, const void *, const void *);
}

/* Starts leaving the menu: puts the player back in the room and prepares a 16-frame camera return to its previous
 * mode (state 3). */
extern "C" void CPlacementMenu_StartExit(CamMove *self) {
    if (self->state != 1) {
        return;
    }
    Actor *hero = gWorld->player;
    CScene_PlaceAtEntrance(gWorld->fc, hero, 0);
    World_PlaceOnGround(gWorld, hero);
    hero->alpha = 0;
    hero->flags |= 1;

    Vec3 oldPos;
    oldPos = gCamera.pos;
    Rot oldRot;
    const Rot &r0 = gCamera.rot;
    oldRot.x      = r0.x;
    oldRot.y      = r0.y;
    oldRot.z      = r0.z;
    Vec3 newPos(0, 0, 0);
    Rot newRot;
    newRot.x = Fx32(0);
    newRot.y = Fx32(0);
    newRot.z = Fx32(0);

    gCamera.SetState(self->mode);
    Camera_Update(&gCamera);
    newPos.x      = gCamera.pos.x;
    newPos.y      = gCamera.pos.y;
    newPos.z      = gCamera.pos.z;
    const Rot &r1 = gCamera.rot;
    newRot        = r1;

    gCamera.SetState(1);
    if (oldPos != gCamera.pos) {
        gCamera.pos   = oldPos;
        gCamera.dirty = 1;
    }
    gCamera.SetRot(oldRot);

    Vec3 toPos;
    Rot toRot;
    toRot.x = newRot.x;
    toRot.y = newRot.y;
    toRot.z = newRot.z;
    toPos   = newPos;
    s32 dPos[3];
    s32 dRot[3];
    Vec3_Copy(self->pos0, Camera_GetPosition(&gCamera));
    Vec3_Subtract(dPos, &toPos, self->pos0);
    Vec3_Copy(self->dpos, dPos);
    Rot3_Copy(self->rot0, Camera_GetRotation(&gCamera));
    Rot3_Sub(dRot, &toRot, self->rot0);
    Rot3_Copy(self->drot, dRot);
    self->f60   = 0;
    self->f64   = 0x10;
    self->state = 3;
}

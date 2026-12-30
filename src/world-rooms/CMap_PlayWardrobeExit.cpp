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
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 ax, s32 ay) {
        x.v = ax;
        y.v = ay;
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

struct Mtx44;

struct Slot {
    s32 f0;
    Vec3 pos;
};

struct SlotList {
    u8 pad0[0xc];
};

extern "C" {
void MTX_Identity44_(Mtx44 *);
void MTX_ScaleApply44(Mtx44 *, Mtx44 *, s32, s32, s32);
void Mtx_SetRotation(Mtx44 *, Vec3 *);
void Mtx_TransformPoint44(Vec3 *, Mtx44 *, Vec3 *);
s32 FX_Atan2(s32, s32);
s64 _ll_sdiv(s64, s64);
Slot *CObjBgCollision_FindShape(SlotList *, s32, s32);
extern Fx32 gAngleZero;
extern Fx32 gAngle360Deg;
}

struct Mtx44 {
    s32 m[4][4];
    void Identity() {
        MTX_Identity44_(this);
    }
    void Scale(const Vec3 &s) {
        MTX_ScaleApply44(this, this, s.x.v, s.y.v, s.z.v);
    }
    void Rotate(Vec3 *r) {
        Mtx_SetRotation(this, r);
    }
    void SetTrans(const Vec3 &p) {
        m[3][0] = p.x.v;
        m[3][1] = p.y.v;
        m[3][2] = p.z.v;
    }
};

struct Ent {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    u8 pad4[0x24 - 4];
    SlotList slots;
    u8 pad30[0x78 - 0x30];
    Vec3 pos;
    Vec3 rot;
    Vec3 scale;
    Mtx44 mtx;
    u8 dirty;

    const Vec3 &GetPos() const {
        return pos;
    }
    const Vec3 &GetScale() const {
        return scale;
    }
    Mtx44 *GetMtx() {
        if (dirty == 1) {
            dirty = 0;
            mtx.Identity();
            mtx.Scale(GetScale());
            mtx.Rotate(&rot);
            mtx.SetTrans(GetPos());
        }
        return &mtx;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Game {
    u8 pad0[0xf8];
    Ent *player;
};

struct World {
    u8 pad0[0x12];
    volatile u8 f12; /* volatile: only known way to get the original load order in CMap_PlayWardrobeExit */
    u8 f13;
    u8 pad14[4];
    u8 f18[4];
};

struct Cam {
    u8 pad0[0x2b0];
    Fx32 yaw;
};

struct Self {
    u8 pad0[8];
    s32 state;
};

struct Msg26 {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[8];
};

struct Msg03 {
    u8 pad0[0x30];
    u16 f30;
    u8 pad32[3];
    u8 f35;
    u8 pad36[6];
};

struct Msg21 {
    u8 pad0[0x10];
    Ent *f10;
    u16 f14;
    s32 f18;
};

struct Msg3d {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[8];
};

struct Msg08 {
    u8 pad0[0x1c];
    u16 f1c;
    u8 pad1e[0x2c - 0x1e];
    s32 f2c;
    u16 f30;
    u8 pad32[0x48 - 0x32];
};

extern "C" {
extern Game *gWorld;
extern World *gState;
extern Cam gCamera;
void Player_RestorePosition(void *, Ent *);
Ent *World_FindNearestActor(Game *, Ent *, s32, s32, Fx32, s32, s32);
void CCoreStateControllerParams_Ctor(void *);
void CAnimationControllerParams_Ctor(void *);
void CWaitForControllerParams_Ctor(void *);
void CMessageControllerParams_Ctor(void *);
void CClothingControllerParams_Ctor(void *);
void Actor_PushController(Ent *, s32, void *, s32);
void ControllerParams_Dtor(void *);
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(FX_Atan2(y.v, x.v));
}

static inline Fx32 Wrap(Fx32 a) {
    while (a.v < gAngleZero.v) {
        a.v += gAngle360Deg.v;
    }
    while (a.v > gAngle360Deg.v) {
        a.v -= gAngle360Deg.v;
    }
    return a;
}

static inline Fx32 RadToDeg(Fx32 a) {
    return Fx32(_ll_sdiv((s64) a.v * 0xb4000, 0x3243));
}

/* State 0x10: turns the camera to face away from actor 0xb3, moves the player to that actor's slot 2 and
   queues the player's message sequence. */

/* On return in mode 0x10 or 0x11, puts the player back; in mode 0x10 also makes them step out of object 0xB3,
 * change outfit (State+0x13) and play the animations. */
extern "C" void CMap_PlayWardrobeExit(Self *self) {
    Ent *player = gWorld->player;
    Player_RestorePosition(gState->f18, player);
    if (self->state != 0x10) {
        return;
    }
    Ent *wardrobe = World_FindNearestActor(gWorld, player, 11, 0xb3, 0x384000, -1, 1);
    if (wardrobe == 0) {
        return;
    }
    Vec3 v(0, 0, -0xa000);
    Vec3 exitPoint;
    Mtx_TransformPoint44(&exitPoint, wardrobe->GetMtx(), &v);
    Vec2 d(0, 0);
    d.x         = exitPoint.x - wardrobe->pos.x;
    d.y         = exitPoint.z - wardrobe->pos.z;
    Fx32 ang    = Atan2(d.y, d.x);
    ang         = Wrap(ang);
    gCamera.yaw = RadToDeg(ang);
    wardrobe->v2();
    Slot *slot = CObjBgCollision_FindShape(&wardrobe->slots, 2, 0x7fffffff);
    player->SetPos(slot->pos);

    Msg26 coreParams;
    Msg03 animParams;
    Msg08 waitParams;
    Msg21 msgParams;
    Msg3d clothingParams;
    CCoreStateControllerParams_Ctor(&coreParams);
    CAnimationControllerParams_Ctor(&animParams);
    CWaitForControllerParams_Ctor(&waitParams);
    CMessageControllerParams_Ctor(&msgParams);
    msgParams.f10 = wardrobe;
    msgParams.f14 = 0x20;
    msgParams.f18 = 0x88;
    msgParams.f10 = wardrobe;
    Actor_PushController(player, 0x21, &msgParams, 0);
    coreParams.f10 = 0;
    Actor_PushController(player, 0x26, &coreParams, 0);
    u8 oldOutfit = gState->f12;
    if (gState->f13 != oldOutfit) {
        CClothingControllerParams_Ctor(&clothingParams);
        clothingParams.f10 = gState->f13;
        Actor_PushController(player, 0x3d, &clothingParams, 0);
        ControllerParams_Dtor(&clothingParams);
    }
    animParams.f30 = 0xa8;
    animParams.f35 = 0;
    Actor_PushController(player, 3, &animParams, 0);
    waitParams.f1c = 10;
    waitParams.f2c = 0;
    waitParams.f30 = 0xa6;
    Actor_PushController(player, 8, &waitParams, 0);
    msgParams.f14 = 0x20;
    msgParams.f18 = 0x87;
    Actor_PushController(player, 0x21, &msgParams, 0);
    waitParams.f1c = 0x1e;
    waitParams.f30 = 0xa6;
    waitParams.f2c = 0;
    Actor_PushController(player, 8, &waitParams, 0);
    coreParams.f10 = 2;
    Actor_PushController(player, 0x26, &coreParams, 0);
    ControllerParams_Dtor(&msgParams);
    ControllerParams_Dtor(&waitParams);
    ControllerParams_Dtor(&animParams);
    ControllerParams_Dtor(&coreParams);
}

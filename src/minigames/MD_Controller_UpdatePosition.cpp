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
    Fx32 operator+(const Fx32 &b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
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
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
};

struct Mtx44;

extern "C" {
void MTX_Identity44_(Mtx44 *);
void MTX_ScaleApply44(Mtx44 *, Mtx44 *, s32, s32, s32);
void Mtx_SetRotation(Mtx44 *, Vec3 *);
void Mtx_TransformPoint44(Vec3 *, Mtx44 *, Vec3 *);
extern Fx32 gAngleZero;
extern Fx32 gAngle360Deg;
extern Fx32 gAngle90Deg;
extern Fx32 gFxZero;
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

struct Actor {
    u8 pad0[0x78];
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
};

struct Game {
    u8 pad0[0xf8];
    Actor *player;
};

struct Obj {
    u8 pad0[0x3c];
    u8 sub[0xac - 0x3c];
    Fx32 ac;
    Fx32 b0;
    u8 padb4[8];
    Fx32 bc;
};

extern "C" {
extern Game *gWorld;
void MetalDetector_SetGroundPosition(void *, Fx32, Fx32, Fx32);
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

/* Converts the player's position and angle into dig map coordinates (+0xAC, +0xB0, angle +0xBC), aiming at a point
 * 10 units ahead, then moves the displayed ground. */
extern "C" void MD_Controller_UpdatePosition(Obj *self) {
    Actor *actor = gWorld->player;
    Vec3 p(0, 0, 0);
    self->bc = Wrap(actor->rot.y + gAngle90Deg);
    Vec3 t;
    Mtx44 *matrix = actor->GetMtx();
    Vec3 off(gFxZero.v, gFxZero.v, 0xa000);
    Mtx_TransformPoint44(&t, matrix, &off);
    p        = t;
    self->ac = Fx32(0x267000) - p.z;
    self->b0 = p.x - Fx32(-0x176000);
    MetalDetector_SetGroundPosition(self->sub, self->ac, self->b0, self->bc);
}

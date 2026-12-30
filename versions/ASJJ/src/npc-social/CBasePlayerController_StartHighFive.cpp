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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator*(s32 b) const {
        return Fx32((s32) (((s64) v * b + 0x800) >> 12));
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Vec3 &b) {
        Set(b.x, b.y, b.z);
    }
    void Set(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) {
        x = ax;
        y = ay;
        z = az;
    }
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    Vec3 operator*(s32 s) const {
        return Vec3(x * s, y * s, z * s);
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Msg {
    u8 pad0[0x1c];
    void *obj;
    u8 pad1[0x30 - 0x20];
    u16 f30;
    u8 pad2[0x35 - 0x32];
    u8 f35;
    u8 pad3[0x3c - 0x36];
};

struct Obj {
    u8 pad0[0x10];
    Vec3 f10;
    u8 pad1[0x78 - 0x1c];
    Vec3 pos;
    u8 pad2[0xdc - 0x84];
    u8 dirty;
    u8 pad3[0x128 - 0xdd];
    u8 f128;
    const Vec3 &GetPos() const {
        return pos;
    }
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct A {
    u8 pad0[4];
    Obj *obj;
};

extern "C" {
void *CAnimationControllerParams_Ctor(Msg *);
void Actor_PushController(Obj *, s32, Msg *, A *);
void CControllerManager_SendMessage(void *, s32, Obj *, s32);
void Vec3_Normalize(Vec3 *);
void ControllerParams_Dtor(Msg *);
extern Vec3 gVec3Zero;

/* Message 9: places the player 8 units from character target, plays animation 0x40 and sends it message 2,
 * probably for a high five. */
s32 CBasePlayerController_StartHighFive(A *self, Obj *target) {
    Msg params;
    CAnimationControllerParams_Ctor(&params);
    params.f30 = 0x40;
    params.obj = target;
    params.f35 = 1;
    Actor_PushController(self->obj, 3, &params, self);
    CControllerManager_SendMessage(&target->f128, 2, self->obj, 2);
    self->obj->f10 = gVec3Zero;
    Vec3 d         = self->obj->GetPos() - target->GetPos();
    Vec3 n(d);
    n.y = Fx32(0);
    Vec3_Normalize(&n);
    Vec3 t  = n * 0x8000;
    n       = t;
    Vec3 np = n + target->GetPos();
    self->obj->SetPos(np);
    ControllerParams_Dtor(&params);
    return 2;
}
}

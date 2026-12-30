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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(Vec3 &b) {
        *this = b;
    }
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
    Vec3 &operator-=(const Vec3 &b) {
        x -= b.x;
        y -= b.y;
        z -= b.z;
        return *this;
    }
    Vec3 &operator*=(const Fx32 &s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
};

struct Obj {
    u8 pad0[0x68];
    Vec3 *tgt;
    u8 pad1[0x23c - 0x6c];
    Vec3 *last;
    u8 pad2[0x270 - 0x240];
    Fx32 h;
    u8 pad3[0x298 - 0x274];
    Vec3 pos;
    Fx32 speed;
    u8 pad4[0x2b8 - 0x2a8];
    u8 moving;
    u8 pad5[2];
    u8 snd;
};

struct G {
    u8 pad[0xfc];
    void *xfc;
};

extern "C" {
extern G *gWorld;
Fx32 Vec3_LengthSq(const Vec3 &v);
void Vec3_Normalize(Vec3 *v);
void Camera_LookAt(Obj *o, const Vec3 *p);
void CScene_RunScript(void *a, u8 b);

/* State 6: slides the looked-at point toward the new target at speed +0x2A4, then runs the script line set for
 * arrival. */
void Camera_UpdateLookTransition(Obj *camera) {
    Vec3 tgt(*camera->tgt);
    tgt.y += camera->h;
    Vec3 delta = camera->pos - tgt;
    if (camera->moving) {
        if (!(Vec3_LengthSq(delta) < camera->speed * camera->speed)) {
            Vec3_Normalize(&delta);
            delta *= camera->speed;
            camera->pos -= delta;
            Camera_LookAt(camera, &camera->pos);
        } else {
            camera->pos = tgt;
            Camera_LookAt(camera, &camera->pos);
            camera->moving = 0;
            camera->last   = camera->tgt;
            CScene_RunScript(gWorld->xfc, camera->snd);
        }
    } else {
        Camera_LookAt(camera, &tgt);
    }
}
}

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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 a, s32 b, s32 c) :
        x(a),
        y(b),
        z(c) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
    Vec3 &operator+=(const Vec3 &b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
    }
    Vec3 &operator*=(const Fx32 &s) {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

struct Obj {
    Vec3 pos;
    u8 pad0c[0x64 - 0xc];
    u8 dirty;
    void SetPos(const Vec3 &p) {
        if (p != pos) {
            pos   = p;
            dirty = 1;
        }
    }
};

struct Cam {
    s32 f0;
    Fx32 scale;
    Fx32 yoff;
    u8 pad0c[0x24 - 0xc];
    Vec3 pos;
};

extern "C" {
extern Obj gCamera;
void Vec3_RotateY(Vec3 *v, Cam *c);

/* Places the camera around the looked-at point (+0x24) from the angle (+0), distance (+4) and height (+8) of state
 * view. */
void SocialGame_UpdateCamera(Cam *view) {
    Vec3 v(0, 0, 0);
    v = Vec3(0, 0, 0x1000);
    Vec3_RotateY(&v, view);
    v *= view->scale;
    v.y += view->yoff;
    const Vec3 &p = view->pos;
    v += p;
    gCamera.SetPos(v);
}
}

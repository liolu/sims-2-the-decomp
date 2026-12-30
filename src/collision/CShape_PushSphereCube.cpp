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
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(const Fx32 &b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = *this * b;
        return *this;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    Fx32 Abs() const {
        if (*this < Fx32(0)) {
            return -*this;
        }
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 operator-(const Vec3 &b) const {
        return Vec3((x - b.x).v, (y - b.y).v, (z - b.z).v);
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
};

struct Shape {
    void *vt;
    Vec3 pos;
    u8 pad10[3];
    s8 type;
    u8 pad14[4];
    Vec3 half;
};

extern "C" {
Vec3 Vec3_GetNormalized(const Vec3 &v);

/* Contact normal between a point shape and an axis-aligned box: from the closest point of the box, or the
   nearest side face when the point is inside. */

/* Unit contact direction between a sphere and a cube from the closest point of the cube, or the nearest side face
 * when inside. */
Vec3 CShape_PushSphereCube(const Shape *self, const Shape *box) {
    Vec3 c(0, 0, 0);
    Vec3 offset = self->pos - box->pos;
    if (offset.x < -box->half.x) {
        c.x = -box->half.x;
    } else if (offset.x > box->half.x) {
        c.x = box->half.x;
    } else {
        c.x = offset.x;
    }
    if (offset.y < -box->half.y) {
        c.y = -box->half.y;
    } else if (offset.y > box->half.y) {
        c.y = box->half.y;
    } else {
        c.y = offset.y;
    }
    if (offset.z < -box->half.z) {
        c.z = -box->half.z;
    } else if (offset.z > box->half.z) {
        c.z = box->half.z;
    } else {
        c.z = offset.z;
    }
    if (offset == c) {
        offset.y = Fx32(0);
        offset.x *= box->half.z;
        offset.z *= box->half.x;
        if (offset.x.Abs() > offset.z.Abs()) {
            if (offset.x < Fx32(0)) {
                return Vec3(0x1000, 0, 0);
            }
            return Vec3(-0x1000, 0, 0);
        }
        if (offset.z < Fx32(0)) {
            return Vec3(0, 0, 0x1000);
        }
        return Vec3(0, 0, -0x1000);
    }
    return Vec3_GetNormalized(offset - c);
}
}

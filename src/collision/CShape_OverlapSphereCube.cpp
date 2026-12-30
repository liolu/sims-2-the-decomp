/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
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
};

struct Obj {
    void *vt;
    Vec3 pos;
    u8 pad10[8];
    Fx32 r;
};

struct Box {
    void *vt;
    Vec3 pos;
    u8 pad10[8];
    Vec3 ext;
};

extern "C" Fx32 Vec3_LengthSqShifted(const Vec3 *v, s32 sh);

static inline Fx32 MulSh(const Fx32 &a, const Fx32 &b, s32 sh) {
    return Fx32((s32) (((s64) a.v * b.v) >> (12 + sh)));
}

/* Tests the overlap of a sphere and a cube by the distance to the closest point of the cube. */
extern "C" bool CShape_OverlapSphereCube(Obj *self, Box *b) {
    Vec3 c(Fx32(0), Fx32(0), Fx32(0));
    Vec3 offset = self->pos - b->pos;
    if (offset.x < -b->ext.x) {
        c.x = -b->ext.x;
    } else if (offset.x > b->ext.x) {
        c.x = b->ext.x;
    } else {
        c.x = offset.x;
    }
    if (offset.y < -b->ext.y) {
        c.y = -b->ext.y;
    } else if (offset.y > b->ext.y) {
        c.y = b->ext.y;
    } else {
        c.y = offset.y;
    }
    if (offset.z < -b->ext.z) {
        c.z = -b->ext.z;
    } else if (offset.z > b->ext.z) {
        c.z = b->ext.z;
    } else {
        c.z = offset.z;
    }
    c -= offset;
    return Vec3_LengthSqShifted(&c, 1) < MulSh(self->r, self->r, 1);
}

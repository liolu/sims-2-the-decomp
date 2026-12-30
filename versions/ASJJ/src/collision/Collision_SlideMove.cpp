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
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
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
    Vec3 operator*(const Fx32 &s) const {
        return Vec3((x * s).v, (y * s).v, (z * s).v);
    }
};

struct Plane {
    Vec3 n;
    Fx32 d;
    Plane() :
        n(0, 0, 0) {}
    Plane &operator=(const Plane &b) {
        n = b.n;
        d = b.d;
        return *this;
    }
};

struct Res {
    Plane pl;
    Fx32 dist;
    s32 f14;
    bool Close() const {
        return dist <= Fx32(0x1000);
    }
};

struct Slide {
    Vec3 o;
    s32 a;
    s32 n;
    Plane e[3];
    Slide() :
        o(0, 0, 0) {}
};

struct Obj;
struct Box;

extern "C" {
Res Collision_SweepBoxWithActors(Obj *o, const Box *box, const Vec3 &dir, void *mesh);
Vec3 Vec3_ProjectOnPlane(const Vec3 &a, const Vec3 &n);
Fx32 Vec3_Dot(const Vec3 &a, const Vec3 &b);
Vec3 Vec3_GetNormalized(const Vec3 &v);
Fx32 Fx_Mul(const Fx32 &a, Fx32 b);
Fx32 Fx_Sub(const Fx32 &a, Fx32 b);
void Vec3_Set(Vec3 *r, const Fx32 &x, const Fx32 &y, const Fx32 &z);
}

/* The nesting depth of these inlines decides where the temporaries of the cross product live on the stack. */
static inline Vec3 CrossXYZ(const Vec3 &a, const Vec3 &b) {
    Vec3 r;
    Vec3_Set(&r, Fx_Sub(Fx_Mul(a.y, b.z), Fx_Mul(a.z, b.y)), Fx_Sub(Fx_Mul(a.z, b.x), Fx_Mul(a.x, b.z)),
             Fx_Sub(Fx_Mul(a.x, b.y), Fx_Mul(a.y, b.x)));
    return r;
}

static inline Vec3 Cross(const Vec3 &a, const Vec3 &b) {
    return CrossXYZ(a, b);
}

static inline Vec3 operator%(const Vec3 &a, const Vec3 &b) {
    return Cross(a, b);
}

static inline Vec3 Crease(const Plane &a, const Plane &b) {
    return a.n % b.n;
}

extern "C" {
/* Moves by dir against the world: slides along the first contact plane, then along the second one or along the
   crease between both. Returns the allowed movement and the contact planes. */

/* Computes the movement a box can make while sliding on obstacles (three planes at most); returns the vector, the
 * surface and the planes touched. */
Slide Collision_SlideMove(Obj *o, const Box *box, const Vec3 &dir, void *mesh) {
    Slide s;
    Res r1 = Collision_SweepBoxWithActors(o, box, dir, mesh);
    s.a    = r1.f14;
    if (!r1.Close()) {
        s.o = dir;
        s.n = 0;
        return s;
    }
    Vec3 slideDir = Vec3_ProjectOnPlane(dir, r1.pl.n);
    Res r2        = Collision_SweepBoxWithActors(o, box, slideDir, mesh);
    if (!r2.Close()) {
        s.o    = slideDir;
        s.n    = 1;
        s.e[0] = r1.pl;
        return s;
    }
    if (s.a == 0) {
        s.a = r2.f14;
    }
    Vec3 slideDir2 = Vec3_ProjectOnPlane(dir, r2.pl.n);
    if (Vec3_Dot(slideDir2, r1.pl.n) >= Fx32(0)) {
        Res r3 = Collision_SweepBoxWithActors(o, box, slideDir2, mesh);
        if (r3.Close()) {
            s.o = Vec3(0, 0, 0);
            if (s.a == 0) {
                s.a = r3.f14;
            }
            s.n    = 3;
            s.e[0] = r1.pl;
            s.e[1] = r2.pl;
            s.e[2] = r3.pl;
            return s;
        }
        s.o    = slideDir2;
        s.n    = 1;
        s.e[0] = r2.pl;
        return s;
    }
    Vec3 c          = Vec3_GetNormalized(Crease(r1.pl, r2.pl));
    Vec3 creaseMove = c * Vec3_Dot(c, dir);
    Res r4          = Collision_SweepBoxWithActors(o, box, creaseMove, mesh);
    s.e[0]          = r1.pl;
    s.e[1]          = r2.pl;
    if (r4.Close()) {
        s.o = Vec3(0, 0, 0);
        if (s.a == 0) {
            s.a = r4.f14;
        }
        s.n    = 3;
        s.e[2] = r4.pl;
        return s;
    }
    s.o = creaseMove;
    s.n = 2;
    return s;
}
}

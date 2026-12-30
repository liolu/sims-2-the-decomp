/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    s32 Get() const {
        return v;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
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
    Vec3 operator+(const Vec3 &b) const {
        return Vec3((x + b.x).v, (y + b.y).v, (z + b.z).v);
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

struct Tri {
    u8 pad[0xc];
    Plane pl;
};

struct Hit {
    Tri *tri;
    s32 f4;
    Fx32 dist;
    bool Ok() const {
        return dist < Fx32(0x2000);
    }
};

struct Box {
    Fx32 x[2];
    Fx32 y[2];
    Fx32 z[2];
};

struct Slide {
    Vec3 o;
    s32 a;
    s32 n;
    s32 e[3][4];
};

struct Obj {
    void *vt;
    Vec3 pos;
};

struct Out {
    Vec3 pos;
    s32 a;
    s32 hit;
    Plane pl;
    Out() :
        pos(0, 0, 0) {}
};

extern "C" {
Vec3 Vec3_ProjectOnPlane(const Vec3 *a, const Vec3 *n);
Slide Collision_SlideMove(Obj *o, const Box *box, const Vec3 &dir, void *mesh);
void Box_Translate(const Box *b, const Vec3 &v, Box *out);
Fx32 Vec3_Dot(const Vec3 *a, const Vec3 *b);
void Vec3_Copy(Vec3 *a, const Vec3 *b);
void Plane_Copy(void *a, const void *b);
void Collision_SweepBox(void *mesh, Box *b, const Vec3 &dir, Hit *hit);
Fx32 Collision_GetPlaneHeightOffset(const Box *b, const Plane *pl);
Res Collision_TestActors(Obj *a, const Vec3 &dir);

/* Moves a box while sliding on obstacles, tries to climb a step, then snaps it back to the ground. Returns the
 * movement, the surface touched and the ground plane. */
Out Collision_MoveOnGround(Obj *o, Box *box, const Vec3 *dir, void *mesh, const Vec3 *n, s32 minY, s32 down, Fx32 step) {
    Slide r = Collision_SlideMove(o, box, Vec3_ProjectOnPlane(dir, n), mesh);
    if (r.a != 0) {
        Box raisedBox;
        Box_Translate(box, Vec3(0, step.Get(), 0), &raisedBox);
        if (o != NULL) {
            o->pos.y += step;
        }
        Slide stepSlide = Collision_SlideMove(o, &raisedBox, *dir, mesh);
        if (Vec3_Dot(&stepSlide.o, &stepSlide.o) > Vec3_Dot(&r.o, &r.o)) {
            Vec3_Copy(&r.o, &stepSlide.o);
            r.a = stepSlide.a;
            r.n = stepSlide.n;
            Plane_Copy(r.e[0], stepSlide.e[0]);
            Plane_Copy(r.e[1], stepSlide.e[1]);
            Plane_Copy(r.e[2], stepSlide.e[2]);
            r.o.y += step;
        }
        if (o != NULL) {
            o->pos.y -= step;
        }
    }
    Out out;
    out.pos = r.o;
    out.a   = r.a;
    Box b;
    Box_Translate(box, r.o, &b);
    Hit hit;
    Collision_SweepBox(mesh, &b, Vec3(0, -down, 0), &hit);
    if (hit.Ok()) {
        Fx32 snapOffset = Collision_GetPlaneHeightOffset(&b, &hit.tri->pl);
        if (Collision_TestActors(o, r.o + Vec3(0, snapOffset.Get(), 0)).Close() || hit.tri->pl.n.y.v < minY) {
            out.hit = 0;
            return out;
        }
        out.pos.y += snapOffset;
        out.hit = hit.f4;
        out.pl  = hit.tri->pl;
        return out;
    }
    out.hit = 0;
    return out;
}
}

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
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 &operator*=(Fx32 b) {
        *this = Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
        return *this;
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>=(const Fx32 &b) const {
        return v >= b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

static inline s32 Mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3(const Vec3 &b) {
        Copy(b);
    }
    void Copy(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
    }
    Vec3 &operator=(const Vec3 &b) {
        x.v = b.x.v;
        y   = b.y;
        z   = b.z;
        return *this;
    }
    Vec3 &operator+=(const Vec3 &b) {
        x += b.x;
        y += b.y;
        z += b.z;
        return *this;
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
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x + b.x, y + b.y, z + b.z);
    }
    Vec3 operator-(const Vec3 &b) const {
        return Vec3(x - b.x, y - b.y, z - b.z);
    }
    Vec3 operator*(s32 s) const {
        return Vec3(Mul(x.v, s), Mul(y.v, s), Mul(z.v, s));
    }
    bool operator==(const Vec3 &b) const {
        return x == b.x && y == b.y && z == b.z;
    }
    bool operator!=(const Vec3 &b) const {
        if (x != b.x || y != b.y || z != b.z) {
            return true;
        }
        return false;
    }
};

/* collision body of an actor */
struct Body {
    virtual s32 Hit(Body *o);
    virtual Vec3 Normal(Body *o);
    Vec3 pos;
};

struct Ent {
    u8 pad0[0x10];
    Vec3 vel;
    u8 pad1c[8];
    u8 f24[0x78 - 0x24];
    Vec3 pos;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct World;

struct Act {
    u8 pad0[0x28];
    Vec3 target;
    Ent *goal;
    Ent *ent;
    Fx32 radius;
    Fx32 rate;
    u16 anim;
    u8 f46;
    u8 f47;
    u8 f48;
    u8 f49;
    u8 f4a;
    u8 f4b;
    Vec3 next;
    u8 pad58[0x88 - 0x58];
    Vec3 cur;
    Vec3 slide;
    u8 sliding;
    u8 started;
};

extern "C" {
extern World *gWorld;
extern Fx32 gAngleZero;
extern Fx32 gAngle360Deg;
extern const Fx32 gAngle90Deg;
extern Fx32 gAngle5Deg;
void Vec3_Normalize(Vec3 *);
void Vec3_RotateY(Vec3 *, const Fx32 &);
Fx32 Vec3_LengthSq(const Vec3 &);
Fx32 Vec3_Dot(const Vec3 &, const Vec3 &);
s32 FX_Atan2(s32, s32);
void Actor_FacePosition(Ent *, const Vec3 &, s32);
Ent *World_FindNearestActor(World *, Ent *, s32, s32, Fx32, s32, s32);
Body *CObjBgCollision_GetMainShape(void *);
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(FX_Atan2(y.v, x.v));
}

static inline Fx32 GetAngle(const Vec3 &d) {
    return Atan2(d.x, d.z);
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

/* Steering of the walk-to action: turns the walking direction towards the next path point, and slides along the
   nearest actor when it is in the way. */

/* Computes this frame's velocity: aims at the next path point, turns gradually and slides at 90 degrees along the
 * nearest actor on collision. */
extern "C" void CWaypointController_Steer(Act *self) {
    Ent *ent = self->ent;
    Vec3 d0  = self->next - ent->GetPos();
    Vec3 d   = d0;
    d.y      = Fx32(0);
    Vec3_Normalize(&d);
    d *= self->rate;
    if (self->started == 0) {
        self->cur.Copy(d);
        self->sliding = 0;
        self->slide   = Vec3(0, 0, 0);
        self->started = 1;
    }
    if (self->cur != d && self->f49 == 0) {
        Vec3 turnedPlus  = self->cur;
        Vec3 turnedMinus = self->cur;
        Vec3_RotateY(&turnedPlus, gAngle5Deg);
        Vec3_RotateY(&turnedMinus, -gAngle5Deg);
        const Vec3 &r =
            Vec3_LengthSq(Vec3(d0 + turnedPlus)) > Vec3_LengthSq(Vec3(d0 + turnedMinus)) ? turnedPlus : turnedMinus;
        Vec3 a   = (r - self->cur) * 0x2000 + self->cur - d;
        Vec3 b   = self->cur - d;
        Fx32 ang = Wrap(GetAngle(a) - GetAngle(b));
        if (ang >= gAngle90Deg && ang <= gAngle90Deg * Fx32(0x3000)) {
            self->cur.Copy(d);
        } else {
            self->cur.Copy(r);
        }
    }
    d.Copy(self->cur);
    ent->vel.Copy(d);
    Actor_FacePosition(ent, ent->GetPos() + d, 0);
    u8 sliding    = self->sliding;
    self->sliding = 0;
    Ent *hit      = World_FindNearestActor(gWorld, ent, -1, -1, Fx32(0x384000), -1, 1);
    if (hit == 0) {
        return;
    }
    if (self->f49 != 0) {
        return;
    }
    Body *body  = CObjBgCollision_GetMainShape(ent->f24);
    Body *other = CObjBgCollision_GetMainShape(hit->f24);
    if (body == 0) {
        return;
    }
    if (other == 0) {
        return;
    }
    body->pos += d;
    if (body->Hit(other) == 0) {
        return;
    }
    Vec3 n(0, 0, 0);
    Vec3 dir(0, 0, 0);
    Vec3 e1(0, 0, 0);
    Vec3 e2(0, 0, 0);
    body->pos -= d;
    n   = body->Normal(other);
    n.y = Fx32(0);
    Vec3_Normalize(&n);
    n *= self->rate;
    e1.Copy(n);
    e2.Copy(n);
    Vec3_RotateY(&e1, gAngle90Deg);
    Vec3_RotateY(&e2, -gAngle90Deg);
    if (sliding != 0 && (e1 == self->slide || e2 == self->slide)) {
        dir.Copy(e1 == self->slide ? e1 : e2);
    } else if (sliding != 0) {
        Vec3 s1 = self->slide + e1;
        Vec3 s2 = self->slide + e2;
        if (Vec3_Dot(self->slide, e1) == Fx32(0)) {
            s1 = d0 + e1;
            s2 = d0 + e2;
        }
        dir.Copy(Vec3_LengthSq(s1) > Vec3_LengthSq(s2) ? e1 : e2);
    } else {
        Vec3 t1 = self->cur + e1;
        Vec3 t2 = self->cur + e2;
        dir.Copy(Vec3_LengthSq(t1) > Vec3_LengthSq(t2) ? e1 : e2);
    }
    self->sliding = 1;
    self->slide.Copy(dir);
    self->cur.Copy(dir);
    ent->vel.Copy(dir);
    Actor_FacePosition(ent, ent->GetPos() + dir, 0);
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" {
s32 FX_Sqrt(s32);
s32 FX_Div(s32, s32);
}

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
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
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    Fx32 operator>>(s32 n) const {
        return Fx32(v >> n);
    }
    Fx32 operator<<(s32 n) const {
        return Fx32(v << n);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
};

static inline Fx32 Sqrt(const Fx32 &a) {
    return Fx32(FX_Sqrt(a.v));
}

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(const Fx32 &a, const Fx32 &b) :
        x(a),
        y(b) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2 operator+(const Vec2 &b) const {
        return Vec2(x + b.x, y + b.y);
    }
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x - b.x, y - b.y);
    }
    Vec2 operator*(const Fx32 &s) const {
        return Vec2(x * s, y * s);
    }
    Fx32 Dot(const Vec2 &b) const {
        return x * b.x + y * b.y;
    }
    Fx32 LengthSq() const {
        return x * x + y * y;
    }
};

struct Ball {
    Vec2 pos;
    Vec2 vel;
    Fx32 radius;
    u8 kind;
};

struct Hit {
    Fx32 t;
    Ball *a;
    Ball *b;
    Vec2 n;
    u8 kind;
};

static inline Fx32 Dot(const Vec2 &a, const Vec2 &b) {
    return a.Dot(b);
}

static inline Fx32 LengthSq(const Vec2 &a) {
    return a.LengthSq();
}

/* Computes when balls a and b will touch; if that is before out->t, stores the time, balls and normal there and
 * returns 1. */
extern "C" s32 ArcadeBilliards_TestBalls(Ball *a, Ball *b, Hit *out) {
    Vec2 deltaPos = b->pos - a->pos;
    Fx32 r        = a->radius + b->radius;
    Fx32 c        = LengthSq(deltaPos) - r * r;
    Vec2 deltaVel = b->vel - a->vel;
    Fx32 bb       = Dot(deltaPos, deltaVel);
    Fx32 aa       = Dot(deltaVel, deltaVel);

    if (aa < Fx32(0x10) * Fx32(0x10)) {
        return 0;
    }
    if (bb >= Fx32(0)) {
        return 0;
    }
    if (c > Fx32(0)) {
        Fx32 disc = (bb >> 4) * (bb >> 4) - (aa >> 4) * (c >> 4);
        if (disc < Fx32(0)) {
            return 0;
        }
        Fx32 sum = bb + (Sqrt(disc) << 4);
        Fx32 num = -sum;
        if (num < Fx32(0)) {
            return 0;
        }
        if (num > out->t * aa) {
            return 0;
        }
        out->t    = num / aa;
        out->n    = deltaPos + deltaVel * out->t;
        out->a    = a;
        out->b    = b;
        out->kind = 0;
        return 1;
    } else {
        out->t    = Fx32(0);
        out->n    = deltaPos;
        out->a    = a;
        out->b    = b;
        out->kind = 0;
        return 1;
    }
}

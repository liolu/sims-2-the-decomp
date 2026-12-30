/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Sqrt(s32);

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
    bool operator<(Fx32 b) const {
        return v < b.v;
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
    Vec2() :
        x(0),
        y(0) {}
    Vec2(const Fx32 &a, const Fx32 &b) :
        x(a),
        y(b) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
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
};

struct Ball {
    Vec2 pos;
    Vec2 vel;
    Fx32 radius;
    u8 kind;
};

struct Game {
    u8 *f0;
    Ball ball;
    u8 pad1c[0xac - 0x1c];
    u8 state;
    u8 timer;
    u8 x;
    u8 y;
};

struct Pad {
    u16 f0;
    u16 held;
    u16 f4;
    u16 trig;
};

extern "C" {
extern Pad *gPad;
extern Game *gArcadeBilliards;
extern u16 data_02125788[][16];
extern u16 data_02125714[];
void ArcadeBilliards_DrawSprite(s32, s32, u16 *, s32);
Fx32 Vec2_Length(const Vec2 *);
void Fx_FromDouble(Fx32 *, double);
s32 Fx_IsGreater(const Fx32 *, Fx32);
void Fx_FromInt(Fx32 *, s32);
Fx32 Fx_Divide(const Fx32 *, Fx32);
void Vec2_Scale(Vec2 *, const Fx32 *);
void Vec2_SetZero(Vec2 *);
void Sound_PlayAt(s32, void *);
}

static inline Fx32 Recip(const Fx32 &a) {
    Fx32 one;
    Fx_FromInt(&one, 1);
    return Fx_Divide(&one, a);
}

static inline void Normalize(Vec2 *v) {
    Fx32 len = Vec2_Length(v);
    Fx32 eps;
    Fx_FromDouble(&eps, 0.0002f);
    if (Fx_IsGreater(&len, eps)) {
        Fx32 inv = Recip(len);
        Vec2_Scale(v, &inv);
    } else {
        Vec2_SetZero(v);
    }
}

/* The stack slots of Normalize's locals depend on how deep it is inlined: these forwarders give the original depth. */
static inline void Norm2(Vec2 *v) {
    Normalize(v);
}

static inline void Norm3(Vec2 *v) {
    Norm2(v);
}

static inline void Norm4(Vec2 *v) {
    Norm3(v);
}

static inline void Norm5(Vec2 *v) {
    Norm4(v);
}

static inline void Norm6(Vec2 *v) {
    Norm5(v);
}

/* Left/right move the cue, B starts the power gauge then shoots the cue ball; the offset from the ball center
 * gives the direction. */
extern "C" void ArcadeBilliards_UpdateCue(void) {
    if (gPad->held & 0x20) {
        s32 n = gArcadeBilliards->x - 2;
        if (n > 0) {
            gArcadeBilliards->x = n;
        }
    } else if (gPad->held & 0x10) {
        s32 n = gArcadeBilliards->x + 2;
        if (n < 0x7f) {
            gArcadeBilliards->x = n;
        }
    }
    switch (gArcadeBilliards->state) {
        case 0:
            if (gPad->trig & 2) {
                gArcadeBilliards->state = 1;
                gArcadeBilliards->timer = 0;
            }
            break;
        case 1: {
            gArcadeBilliards->timer++;
            if (gArcadeBilliards->timer >= 0x40) {
                gArcadeBilliards->timer = 0;
            }
            u8 power = (gArcadeBilliards->timer > 0x20 ? 0x40 - gArcadeBilliards->timer : gArcadeBilliards->timer) / 2;
            ArcadeBilliards_DrawSprite(2, 0x6e, data_02125788[power], 1);
            if (gPad->trig & 2) {
                if (Fx32(gArcadeBilliards->x << 12) < gArcadeBilliards->ball.pos.x + gArcadeBilliards->ball.radius &&
                    Fx32(gArcadeBilliards->x << 12) >= gArcadeBilliards->ball.pos.x - gArcadeBilliards->ball.radius) {
                    /* where the vertical line at x meets the ball: y^2 + b*y + c = 0 */
                    Vec2 p;
                    p.x    = Fx32(gArcadeBilliards->x << 12);
                    Fx32 b = Fx32(-0x2000) * gArcadeBilliards->ball.pos.y;
                    Fx32 c = Fx32((gArcadeBilliards->x * gArcadeBilliards->x) << 12) -
                             Fx32(gArcadeBilliards->x << 13) * gArcadeBilliards->ball.pos.x +
                             gArcadeBilliards->ball.pos.x * gArcadeBilliards->ball.pos.x +
                             gArcadeBilliards->ball.pos.y * gArcadeBilliards->ball.pos.y -
                             gArcadeBilliards->ball.radius * gArcadeBilliards->ball.radius;
                    Fx32 discriminant = b * b - Fx32(0x4000) * c;
                    if (discriminant >= Fx32(0)) {
                        Fx32 root = Sqrt(discriminant);
                        p.y       = (-b + root) * Fx32(0x800);
                        Vec2 dir  = p - gArcadeBilliards->ball.pos;
                        Norm6(&dir);
                        Vec2 shot;
                        shot.x                     = Fx32(0);
                        shot.y                     = Fx32(-0x1800) * Fx32((power + 4) << 12);
                        gArcadeBilliards->ball.vel = dir * dir.Dot(shot);
                        gArcadeBilliards->state    = 2;
                        Sound_PlayAt(0x264, gArcadeBilliards->f0 + 0x78);
                    }
                } else {
                    gArcadeBilliards->state = 0;
                }
            }
            break;
        }
    }
    ArcadeBilliards_DrawSprite(gArcadeBilliards->x, gArcadeBilliards->y, data_02125714, 1);
}

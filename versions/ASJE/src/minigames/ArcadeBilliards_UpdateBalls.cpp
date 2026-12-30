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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator*(s64 b) const {
        return Fx32((s32) ((v * b + 0x800) >> 12));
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
    s32 ToInt() const {
        return v >> 12;
    }
};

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
    Vec2 &operator+=(const Vec2 &b) {
        *this = *this + b;
        return *this;
    }
    Vec2 operator*(const Fx32 &s) const {
        return Vec2(x * s, y * s);
    }
    Vec2 operator*(s64 s) const {
        return Vec2(x * s, y * s);
    }
    Vec2 &operator*=(s64 s) {
        *this = *this * s;
        return *this;
    }
    Fx32 LengthSq() const {
        return x * x + y * y;
    }
    bool operator==(const Vec2 &b) const {
        return x == b.x && y == b.y;
    }
    bool operator!=(const Vec2 &b) const {
        return !(*this == b);
    }
};

enum BallKind {
    BALL_CUE,
    BALL_TARGET,
    BALL_POTTED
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
    Hit() :
        n(0, 0) {}
    void Init(Fx32 r) {
        t    = r;
        a    = 0;
        b    = 0;
        kind = 3;
    }
};

struct Game {
    u8 *f0;
    Ball ball[7];
    u8 state;
    u8 timer;
    u8 x;
    u8 y;
    u32 score;
    u32 bonus;
};

extern "C" {
extern Game *gArcadeBilliards;
extern u8 gBilliardsBallStart[][2];
extern u16 data_02125acc[];
s32 ArcadeBilliards_TestCushion(Ball *ball, u8 side, Hit *out);
s32 ArcadeBilliards_TestPocket(Ball *ball, u8 i, Hit *out);
s32 ArcadeBilliards_TestBalls(Ball *a, Ball *b, Hit *out);
void ArcadeBilliards_ResolveHit(Hit *h);
void ArcadeBilliards_DrawSprite(s32, s32, u16 *, s32);
}

static inline void ResetBall(s32 i) {
    Ball *b   = &gArcadeBilliards->ball[i];
    b->pos.x  = Fx32(gBilliardsBallStart[i][0] << 12);
    b->pos.y  = Fx32(gBilliardsBallStart[i][1] << 12);
    b->vel.x  = Fx32(0);
    b->vel.y  = Fx32(0);
    b->kind   = i == 0 ? BALL_CUE : BALL_TARGET;
    b->radius = Fx32(0x8000);
}

static inline void ResetBalls() {
    for (s32 i = 0; i < 7; i++) {
        ResetBall(i);
    }
}

/* Table minigame step: moves the balls from hit to hit for one frame, applies friction, draws them and,
   once everything stands still after a shot, racks the table again or puts the cue ball back. */

/* Simulates and draws the 7 balls, at most 20 hits per frame, with friction 0xF33; re-racks when everything is
 * potted, otherwise lowers the bonus by 20 (minimum 50). */
extern "C" void ArcadeBilliards_UpdateBalls(void) {
    s32 n;
    s32 j;
    Fx32 timeLeft = Fx32(0x1000);

    for (n = 0; n < 20 && timeLeft > Fx32(0x20); n++) {
        Hit hit;
        hit.Init(timeLeft);
        for (s32 i = 0; i < 7 && hit.t > Fx32(0); i++) {
            Ball *b = &gArcadeBilliards->ball[i];
            if (b->kind == BALL_POTTED) {
                continue;
            }
            for (j = 0; j < 4 && hit.t > Fx32(0); j++) {
                ArcadeBilliards_TestCushion(b, j, &hit);
            }
            for (j = 0; j < 6; j++) {
                ArcadeBilliards_TestPocket(b, j, &hit);
            }
            for (s32 k = i + 1; k < 7 && hit.t > Fx32(0); k++) {
                if (gArcadeBilliards->ball[k].kind != BALL_POTTED) {
                    ArcadeBilliards_TestBalls(b, &gArcadeBilliards->ball[k], &hit);
                }
            }
        }
        timeLeft -= hit.t;
        hit.t -= Fx32(0xcc);
        if (hit.t > Fx32(0)) {
            for (s32 m = 0; m < 7; m++) {
                Ball *b = &gArcadeBilliards->ball[m];
                b->pos += b->vel * hit.t;
            }
        }
        ArcadeBilliards_ResolveHit(&hit);
    }

    s32 moving  = 0;
    s32 cleared = 1;
    for (s32 i = 0; i < 7; i++) {
        Ball *b = &gArcadeBilliards->ball[i];
        if (b->kind == BALL_POTTED) {
            continue;
        }
        if (b->kind != BALL_CUE) {
            cleared = 0;
        }
        b->vel *= (s64) 0xf33; /* 0.95 */
        if (b->vel.LengthSq() < Fx32(0x28)) {
            b->vel = Vec2(0, 0);
        }
        if (b->vel != Vec2(0, 0)) {
            moving = 1;
        }
        ArcadeBilliards_DrawSprite((u8) (b->pos.x - b->radius).ToInt(), (u8) (b->pos.y - b->radius).ToInt(), data_02125acc,
                                   (u8) (i == 0 ? 1 : 3));
    }
    if (moving) {
        return;
    }
    if (gArcadeBilliards->state != 2) {
        return;
    }
    gArcadeBilliards->state = 0;
    if (cleared == 1) {
        ResetBalls();
        gArcadeBilliards->score = 0;
        gArcadeBilliards->bonus = 200;
    } else {
        ResetBall(0);
        gArcadeBilliards->bonus -= 20;
        if (gArcadeBilliards->bonus < 50) {
            gArcadeBilliards->bonus = 50;
        }
    }
}

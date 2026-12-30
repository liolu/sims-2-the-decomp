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
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 a, s32 b) :
        x(a),
        y(b) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    void Zero() {
        x = y = Fx32(0);
    }
};

struct Elem {
    Vec2 p;
    Vec2 d;
    Fx32 s;
    u8 f;
    Elem() :
        p(0, 0),
        d(0, 0) {}
};

extern "C" {
extern u8 gBilliardsPockets[][2];
s32 ArcadeBilliards_TestBalls(void *o, Elem *e, Elem *out);
}

/* Tests whether ball ball falls into pocket i (0 to 5, table gBilliardsPockets, radius 2.5); if so stores a type 2
 * hit in out and returns 1. */
extern "C" s32 ArcadeBilliards_TestPocket(void *ball, s32 i, Elem *out) {
    Elem pocket;
    pocket.p = Vec2((gBilliardsPockets[i][0] + 8) << 12, (gBilliardsPockets[i][1] + 8) << 12);
    pocket.d.Zero();
    pocket.s = Fx32(0x2800);

    pocket.f = 1;
    if (ArcadeBilliards_TestBalls(ball, &pocket, out)) {
        out->f = 2;
        return 1;
    }
    return 0;
}

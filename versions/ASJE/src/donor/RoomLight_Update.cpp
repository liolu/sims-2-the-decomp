/* compiler: 1.2/sp2p3  */
#include "game.h"
/* func_02085d3c from sims-2-the/src/auto/func_02085d3c.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
extern "C" {
extern s32 FX_Div(s32, s32);
extern GameState *gState;
}
struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};
static inline Fx32 Id(Fx32 x) {
    return x;
}
struct Time {
    s32 h;
    s32 m;
    s32 s;
};
struct Sub {
    u8 pad[0x38];
};
struct Obj {
    void *arr[2];
    Sub subs[2];
    Fx32 t;
};
extern "C" {
extern void RoomLight_Interpolate(Obj *, void *, Sub *, Fx32);

/* Recomputes both room lighting sets from the game time (State+0x4800) divided by 86400 seconds. */
void RoomLight_Update(Obj *lighting) {
    Time clock = *(Time *) gState->time;
    Fx32 r     = Fx32(Id(Fx32((clock.s + (clock.m * 60 + clock.h * 3600)) << 12) / Fx32(0x15180000)));
    s32 i;
    if (r != lighting->t) {
        lighting->t = r;
    }
    for (i = 0; i < 2; i++) {
        RoomLight_Interpolate(lighting, lighting->arr[i], &lighting->subs[i], lighting->t);
    }
}
}

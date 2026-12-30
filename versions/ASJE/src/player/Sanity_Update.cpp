/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Div(s32, s32);

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator*(s32 n) const {
        return Fx32(v * n);
    }
    Fx32 &Reduce(s32 lvl, s32 pct) {
        *this -= *this * Fx32((lvl * pct) << 12) / Fx32(0x64000);
        return *this;
    }
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
};

struct Actor {
    u8 pad[0xe0];
    u8 fe0[4];
};

struct G1 {
    u8 pad[0xf4];
    s32 ff4;
    Actor *q;
};

struct G2 {
    u8 pad[0xdac];
    s32 *fdac;
};

struct G3 {
    u32 flags;
    u8 pad4[0x5d - 4];
    u8 f5d;
};

struct Ent {
    s32 timer;
    s32 count;
    s32 state;
};

struct Obj {
    Fx32 v;
    Fx32 max;
    s32 f8;
    Fx32 rate;
    Ent e[5];
    s32 cd;
    s32 sel;
    Fx32 f54[5];
    Fx32 f68;
    s32 f6c;
    s32 f70;
    u8 f74;

    void Clamp() {
        if (v < Fx32(0)) {
            v = Fx32(0);
        }
        if (v > max) {
            v = max;
        }
    }
};

extern "C" {
extern G1 *gWorld;
extern G2 *gGame;
extern G3 *gState;
extern const Fx32 data_0213e428;
extern s32 data_0211fa04[];

void CFailureControllerParams_Ctor(void *);
void ControllerParams_Dtor(void *);
s32 CControllerManager_GetTopType(void *);
s32 State_GetFlag(G3 *, s32);
void Sanity_UpdateUrges(Obj *);
void Sanity_ApplyActivity(Obj *);
void Sanity_StartCollapse(Obj *);
s32 CControllerManager_HasController(void *, s32, s32);
void CControllerManager_KillByType(void *, s32, s32);
void Game_OpenMenu(G2 *, s32, s32, s32, s32, s32);
void Actor_PushController(Actor *, s32, void *, s32);
}

struct Evt {
    s32 w[4];
    s32 f10;
    s32 f14;
    u8 f18;
};

/* Lowers Sanity every frame (+0 value, +4 maximum, +0xC rate), faster in the desert or in the freezer, and
 * triggers the breakdown at 0. */
extern "C" void Sanity_Update(Obj *sanity) {
    s32 i;
    Ent *urge;
    Actor *hero;
    s32 paused;
    s32 topType;
    if (sanity->f74 == 0) {
        return;
    }
    hero = gWorld->q;
    if (hero == 0) {
        return;
    }
    topType = CControllerManager_GetTopType(hero->fe0);
    // keep !(topType == 0x32): with `topType != 0x32` mwccarm 1.2 randomly merges it into the bit mask of the other values
    paused = (topType != 7 && topType != 17 && topType != 18 && topType != 19 && !(topType == 0x32)) ||
             (gState->flags & 0x80) || (gState->flags & 0x40);
    if (topType == 7 && !paused && State_GetFlag(gState, 0x36)) {
        Sanity_UpdateUrges(sanity);
    }
    if (!State_GetFlag(gState, 0x13)) {
        if (sanity->v < Fx32(0x1000)) {
            sanity->v = Fx32(0x1000);
        }
    }
    Sanity_ApplyActivity(sanity);
    if (sanity->v <= Fx32(0)) {
        if (topType == 7) {
            s32 menuType = gGame->fdac != 0 ? gGame->fdac[1] : 0x32;
            if (menuType == 12) {
                Sanity_StartCollapse(sanity);
                return;
            }
        }
        if (topType == 18 || topType == 17 || topType == 19 || CControllerManager_HasController(hero->fe0, 0x32, 0)) {
            CControllerManager_KillByType(hero->fe0, 18, 0);
            CControllerManager_KillByType(hero->fe0, 17, 0);
            CControllerManager_KillByType(hero->fe0, 19, 0);
            CControllerManager_KillByType(hero->fe0, 0x32, 1);
            Game_OpenMenu(gGame, 12, 1, 0, 0, 0);
        } else {
            return;
        }
    }
    if (topType == 7) {
        urge = sanity->e;
        for (i = 0; i < 5; i++, urge++) {
            if (urge->state == 1 || urge->state == 3) {
                Evt failParams;
                CFailureControllerParams_Ctor(&failParams);
                failParams.f18 = 1;
                failParams.f10 = data_0211fa04[i];
                Actor_PushController(hero, 0x33, &failParams, 0);
                sanity->f54[i] = Fx32(0x1e0000);
                sanity->f68    = Fx32(0x1e0000);
                urge->state++;
                ControllerParams_Dtor(&failParams);
                break;
            }
        }
    }
    sanity->v = sanity->v + sanity->rate;
    sanity->Clamp();
    sanity->rate = sanity->sel != -1 ? data_0213e428 : Fx32(0);
    if (sanity->v <= Fx32(0)) {
        sanity->rate = Fx32(0);
    }
    if (gWorld->ff4 == 9 && !CControllerManager_HasController(hero->fe0, 0x12, 0)) {
        sanity->rate = Fx32(data_0213e428.v * 2).Reduce(gState->f5d, 5);
    }
    if (gWorld->ff4 == 10) {
        sanity->rate = Fx32(data_0213e428.v * 2).Reduce(gState->f5d, 5);
    }
    if (!State_GetFlag(gState, 0x13) && State_GetFlag(gState, 0x10)) {
        sanity->rate = Fx32(0x16c0);
    }
    if (paused) {
        sanity->rate = Fx32(0);
        if (sanity->v.v == 0) {
            sanity->v.v = 1;
        }
    }
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32;
struct Vec3;

extern "C" {
Fx32 Fx_Add(const Fx32 *, Fx32);
Fx32 Fx_Sub(const Fx32 *, Fx32);
Fx32 Fx_Mul(const Fx32 *, Fx32);
Fx32 Fx_Divide(const Fx32 *, Fx32);
void Fx_MulAssign(Fx32 *, Fx32);
Vec3 Vec3_Set(const Fx32 &, const Fx32 &, const Fx32 &);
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
    Fx32 &operator+=(Fx32 b) {
        v += b.v;
        return *this;
    }
    Fx32 &operator-=(Fx32 b) {
        v -= b.v;
        return *this;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator-() const {
        return Fx32(-v);
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    bool operator!=(Fx32 b) const {
        return v != b.v;
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(s32 b) const {
        return v > b;
    }
    Fx32 &operator+=(s32 b) {
        v += b;
        return *this;
    }
    Fx32 &operator-=(s32 b) {
        v -= b;
        return *this;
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
        Fx_MulAssign(&x, s);
        Fx_MulAssign(&y, s);
        Fx_MulAssign(&z, s);
        return *this;
    }
    /* The operators forward through a few inline levels, and the named vectors below use Plus / Minus / Times / Over:
       the nesting depth decides where the component temporaries sit in the stack frame. */
    Vec3 Add0(const Vec3 &b) const {
        return Add1(b);
    }
    Vec3 Add1(const Vec3 &b) const {
        return Vec3_Set(Fx_Add(&x, b.x), Fx_Add(&y, b.y), Fx_Add(&z, b.z));
    }
    Vec3 operator+(const Vec3 &b) const {
        return Add0(b);
    }
    Vec3 Sub0(const Vec3 &b) const {
        return Sub1(b);
    }
    Vec3 Sub1(const Vec3 &b) const {
        return Vec3_Set(Fx_Sub(&x, b.x), Fx_Sub(&y, b.y), Fx_Sub(&z, b.z));
    }
    Vec3 operator-(const Vec3 &b) const {
        return Sub0(b);
    }
    Vec3 Mul0(const Fx32 &b) const {
        return Mul1(b);
    }
    Vec3 Mul1(const Fx32 &b) const {
        return Vec3_Set(Fx_Mul(&x, b), Fx_Mul(&y, b), Fx_Mul(&z, b));
    }
    Vec3 operator*(const Fx32 &b) const {
        return Mul0(b);
    }
    Vec3 Div0(const Fx32 &b) const {
        return Div1(b);
    }
    Vec3 Div1(const Fx32 &b) const {
        return Vec3_Set(Fx_Divide(&x, b), Fx_Divide(&y, b), Fx_Divide(&z, b));
    }
    Vec3 operator/(const Fx32 &b) const {
        return Div0(b);
    }
    Vec3 Plus(const Vec3 &b) const {
        return *this + b;
    }
    Vec3 Minus(const Vec3 &b) const {
        return *this - b;
    }
    Vec3 Times(const Fx32 &b) const {
        return *this * b;
    }
    Vec3 Over(const Fx32 &b) const {
        return *this / b;
    }
    bool IsZero() const {
        return x == Fx32(0) && y == Fx32(0) && z == Fx32(0);
    }
};

static inline Vec3 Cross2(const Vec3 &a, const Vec3 &b) {
    return Vec3_Set(Fx_Sub(&Fx_Mul(&a.y, b.z), Fx_Mul(&a.z, b.y)), Fx_Sub(&Fx_Mul(&a.z, b.x), Fx_Mul(&a.x, b.z)),
                    Fx_Sub(&Fx_Mul(&a.x, b.y), Fx_Mul(&a.y, b.x)));
}
static inline Vec3 Cross1(const Vec3 &a, const Vec3 &b) {
    return Cross2(a, b);
}
static inline Vec3 Cross(const Vec3 &a, const Vec3 &b) {
    return Cross1(a, b);
}

struct C16 {
    u16 v;
};

struct U16Pair {
    u16 a, b;
    U16Pair() {
        u16 *p = (u16 *) this;
        p[0]   = 0;
        p[1]   = 0;
    }
};

struct U8Quad {
    u8 a, b, c, d;
    U8Quad() {
        u8 *p = (u8 *) this;
        p[0]  = 0;
        p[1]  = 0;
        p[2]  = 0;
        p[3]  = 0;
    }
};

struct Col {
    virtual s32 Hit(Col *);
    Vec3 pos;
};

struct Xform {
    Vec3 pos;
    u8 pad0c[0x64 - 0xc];
    u8 dirty;
    const Vec3 &GetPos() const {
        return pos;
    }
};

struct Actor {
    u8 pad0[4];
    u32 flags;
    u8 pad8[2];
    u16 id;
    u8 padc[4];
    Vec3 vel;
    u8 pad1c[8];
    u8 col[0x78 - 0x24];
    Xform xf;
    const Vec3 &GetPos() const {
        return xf.pos;
    }
};

struct Stat {
    u8 pad0[0x1a];
    u8 state;
};

struct Move {
    u8 pad[0xc];
};

struct Bar {
    Fx32 cur;
    Fx32 max;
    Fx32 GetCur() const {
        return cur;
    }
    Fx32 GetMax() const {
        return max;
    }
};

struct Game {
    u8 pad0[0x2148];
    u8 f2140[0x24];
    Bar hp;
    u8 pad216c[0x4648 - 0x216c];
    u8 fade[4];
};

struct Scene {
    u8 pad0[0x24];
    u8 bar[0x28];
    u8 f4c;
};

struct Engine {
    u8 pad[0xda8];
    Scene *scene;
};

struct Cam {
    Vec3 pos;
    u8 pad0c[0x238 - 0xc];
    Vec3 *f238;
    Vec3 *follow;
    u8 pad240[0x264 - 0x240];
    s32 state;
    s32 prev;
    void SetState(s32 s);
};

struct World;

struct Battle {
    Vec3 cam;
    Vec3 dcam;
    s32 mode;
    Actor *a;
    Actor *b;
    Xform xf;
    Vec3 dpos;
    u8 *bar;
    u8 bar2[0xb8 - 0x9c];
    Move *moves;
    Stat *stat;
    s32 fc0;
    s32 sel;
    s32 fc8;
    s32 timer;
    u8 flags;
    u8 fd1;
    u8 fd2;
    u8 fd3;
    Fx32 hpA;
    Fx32 maxA;
    Fx32 hpB;
    Fx32 maxB;
    u16 snd[8];
    u16 delay[8];
    Vec3 *f104;
    s32 f108;
    Vec3 posA;
    Vec3 posB;
};

extern "C" {
extern Engine *gGame;
extern Game *gState;
extern u8 data_021259ac[];
extern Move gSocialGameMoves[][3];
extern World *gWorld;
extern Cam gCamera;
extern s32 gAngle180Deg;

void CNPCMoodMeter_SetNpc(void *, u16);
void CMoodMeter_SetRatio(void *, Fx32, s32);
void Npc_SetMood(Stat *, s32, s32);
void Music_Play(s32);
void Bg_LoadFileWithControl(C16, s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
Vec3 Vec3_Add(const Vec3 *, const Vec3 *);
Vec3 Vec3_Subtract(const Vec3 *, const Vec3 *);
void Vec3_Normalize(Vec3 *);
Fx32 Vec3_Length(const Vec3 *);
Col *CObjBgCollision_GetMainShape(void *);
Actor *World_FindNearestActor(World *, Actor *, s32 type = -1, s32 id = -1, Fx32 range = Fx32(0x384000), s32 kind = -1,
                              s32 flag = 1);
Fx32 World_SweepBetween(World *, const Vec3 *, const Vec3 *);
void Transform_SetPosition(Xform *, const Vec3 *);
void Actor_PlayAnim(Actor *, s32, s32, s32, s32);
void Actor_FaceActor(Actor *, Actor *, s32);
s32 CActor_GetBasicAnim(Actor *, s32);
void Weather_SetOverride(u8 *, u8, Fx32);
void Camera_OnStateChange(Cam *);
s32 Vec3_NotEqual(const Vec3 *, const Vec3 *);
void Vec3_Copy(Vec3 *, const Vec3 *);
s32 FX_Atan2(s32, s32);
void SocialGame_SetMode(Battle *, s32);
}

inline void Cam::SetState(s32 s) {
    prev  = state;
    state = s;
    Camera_OnStateChange(this);
}

static inline Fx32 Atan2(Fx32 x, Fx32 z) {
    return Fx32(FX_Atan2(x.v, z.v));
}

static inline Fx32 GetAngle(const Vec3 &d) {
    return Atan2(d.x, d.z);
}

/* The nesting depth decides where the zeroed pair and quad sit in the stack frame. */
static inline void Load1(u32 k) {
    Bg_LoadFileWithControl(C16(), 0x1694, 0, 0, 0x70, (k + 2) << 4, 0x10, U16Pair(), U8Quad(), 6);
}
static inline void Load2(u32 k) {
    Load1(k);
}
static inline void Load3(u32 k) {
    Load2(k);
}
static inline void Load4(u32 k) {
    Load3(k);
}
static inline void Load5(u32 k) {
    Load4(k);
}
static inline void Load6(u32 k) {
    Load5(k);
}

/* Sets up a battle: health bars, background and moves for the opponent's mood, then places both fighters around their
   midpoint (backing off when the ground trace hits something) and prepares the camera flight to the fight. */

/* Starts the social game: sets both health bars (player from State+0x216C, NPC 100), picks moves and music from
 * the NPC mood (gSocialGameMoves), places the two fighters face to face (backing off if the ground sweep hits) and
 * sets up the camera flight. */
extern "C" void SocialGame_Start(Battle *o) {
    u32 moodIndex;

    Scene *hudScene = gGame->scene;
    o->bar          = hudScene->bar;
    hudScene->f4c   = 0;
    o->maxA         = gState->hp.GetMax();
    o->hpA          = gState->hp.GetCur();
    o->maxB         = Fx32(0x64000);
    o->hpB          = o->maxB;
    CNPCMoodMeter_SetNpc(o->bar2, o->b->id);
    CMoodMeter_SetRatio(o->bar2, o->hpB / o->maxB, 0);
    CMoodMeter_SetRatio(o->bar, o->hpA / o->maxA, 0);
    o->fd1    = o->stat->state;
    moodIndex = o->fd1;
    if (moodIndex == 0 || moodIndex > 4) {
        moodIndex = 0;
        Npc_SetMood(o->stat, 5, 0);
    }
    Music_Play(data_021259ac[moodIndex]);
    o->moves = gSocialGameMoves[moodIndex];
    o->fd2   = gState->f2140[moodIndex];
    Load6(moodIndex);

    o->posA = o->a->xf.pos;
    o->posB = o->b->xf.pos;

    Vec3 mid = Vec3_Add(&o->a->xf.pos, &o->b->xf.pos).Over(Fx32(0x2000));
    Vec3 dir = o->a->GetPos().Minus(mid);
    dir.y    = Fx32(0);
    if (dir.IsZero()) {
        dir.x = Fx32(0x4000);
    } else {
        Vec3_Normalize(&dir);
        dir *= Fx32(0x4000);
    }
    Vec3 posA = mid.Plus(dir);
    Vec3 posB = mid.Minus(dir);

    Col *cA   = CObjBgCollision_GetMainShape(o->a->col);
    Col *cB   = CObjBgCollision_GetMainShape(o->b->col);
    Actor *e  = World_FindNearestActor(gWorld, o->a, 0xb);
    Col *hitA = 0;
    Col *hitB = 0;
    if (e != 0) {
        hitA = CObjBgCollision_GetMainShape(e->col);
    }
    e = World_FindNearestActor(gWorld, o->b, 0xb);
    if (e != 0) {
        hitA = CObjBgCollision_GetMainShape(e->col);
    }

    Fx32 sweepA;
    Fx32 sweepB;

    cA->pos += posA - o->posA;
    if (cA != 0 && hitA != 0 && cA->Hit(hitA)) {
        sweepA = Fx32(0);
    } else {
        sweepA = World_SweepBetween(gWorld, &o->posA, &posA);
    }
    cA->pos -= posA - o->posA;
    if (sweepA != Fx32(0x2000)) {
        Vec3 shift = Vec3_Subtract(&posA, &o->posA).Times(sweepA);
        posA       = o->posA + shift;
        posB -= shift;
    }
    cB->pos += posB - o->posB;
    if (cB != 0 && hitB != 0 && cB->Hit(hitB)) {
        sweepB = Fx32(0);
    } else {
        sweepB = World_SweepBetween(gWorld, &o->posB, &posB);
    }
    cB->pos -= posB - o->posB;
    if (sweepB != Fx32(0x2000)) {
        if (sweepA == Fx32(0x2000)) {
            Vec3 shift = Vec3_Subtract(&posB, &o->posB).Times(sweepB);
            posB       = o->posB + shift;
            posA -= shift;
            cA->pos += posA - o->posA;
            Fx32 sweepRetry;
            if (cA != 0 && hitB != 0 && cA->Hit(hitA)) {
                sweepRetry = Fx32(0);
            } else {
                sweepRetry = World_SweepBetween(gWorld, &o->posA, &posA);
            }
            cA->pos -= posA - o->posA;
            if (sweepRetry != Fx32(0x2000)) {
                posA = mid + dir;
                posB = mid - dir;
            }
        } else {
            posA = mid + dir;
        }
    }
    Transform_SetPosition(&o->a->xf, &posA);
    Transform_SetPosition(&o->b->xf, &posB);
    Actor_PlayAnim(o->a, 0, 1, 1, 0);
    o->a->vel = Vec3(0, 0, 0);
    Actor_FaceActor(o->a, o->b, 0);
    Actor_PlayAnim(o->b, CActor_GetBasicAnim(o->b, 1), 0, 1, 0);
    o->b->vel = Vec3(0, 0, 0);
    Actor_FaceActor(o->b, o->a, 0);
    Weather_SetOverride(gState->fade, 9, Fx32(0x199));
    o->a->flags |= 0x40400;
    o->b->flags |= 0x40400;

    Vec3 lookTarget = Vec3_Add(&o->a->xf.pos, &o->b->xf.pos).Over(Fx32(0x2000));
    lookTarget.y += Fx32(0xa000);
    o->f108 = gCamera.state;
    o->f104 = gCamera.f238;
    gCamera.SetState(2);
    gCamera.follow = 0;

    Vec3 look = o->b->GetPos().Minus(o->a->GetPos());
    Vec3 up(0, 0x1000, 0);
    Vec3 side(0, 0, 0);
    Vec3 eye(0, 0, 0);
    Vec3 from(0, 0, 0);
    Vec3 to(0, 0, 0);
    Vec3 d0(0, 0, 0);
    Vec3 d1(0, 0, 0);
    Vec3_Normalize(&look);
    side = Cross(look, up);
    side.y += Fx32(0x400);
    side *= Fx32(0x19000);
    to = Vec3_Add(&o->b->xf.pos, &o->a->xf.pos) / Fx32(0x2000);
    to.y += Fx32(0xa000);
    if (gCamera.f238 != 0) {
        from = *gCamera.f238;
    } else {
        from = to;
    }
    if (Vec3_NotEqual(&from, &o->xf.pos)) {
        Vec3_Copy(&o->xf.pos, &from);
        o->xf.dirty = 1;
    }
    o->dpos        = Vec3_Subtract(&to, &from) / Fx32(0xf000);
    gCamera.follow = &o->xf.pos;
    eye            = to + side;
    d0             = gCamera.pos - o->xf.GetPos();
    o->cam.x       = GetAngle(d0);
    o->cam.y       = Vec3_Length(&d0);
    o->cam.z       = d0.y;
    d1             = eye - to;
    o->dcam.x      = GetAngle(d1);
    o->dcam.y      = Vec3_Length(&d1);
    o->dcam.z      = d1.y;
    o->dcam.x      = o->dcam.x - o->cam.x;
    while (o->dcam.x > gAngle180Deg) {
        o->dcam.x -= gAngle180Deg;
    }
    while (o->dcam.x < Fx32(-gAngle180Deg)) {
        o->dcam.x += gAngle180Deg;
    }
    o->dcam.x = o->dcam.x / Fx32(0xf000);
    o->dcam.y = (o->dcam.y - o->cam.y) / Fx32(0xf000);
    o->dcam.z = (o->dcam.z - o->cam.z) / Fx32(0xf000);
    o->timer  = 0xf;
    SocialGame_SetMode(o, 7);
}

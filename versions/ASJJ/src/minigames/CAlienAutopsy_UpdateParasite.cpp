/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern "C" s32 FX_Atan2(s32, s32);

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
    Fx32 operator*(s32 n) const {
        return Fx32((s32) (((s64) v * (n << 12) + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2() :
        x(0),
        y(0) {}
    Vec2(const Fx32 &ax, const Fx32 &ay) :
        x(ax),
        y(ay) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2 operator*(const Fx32 &b) const {
        return Vec2(x * b, y * b);
    }
    Vec2 operator*(s32 n) const {
        return Vec2(x * n, y * n);
    }
    Vec2 &operator+=(const Vec2 &b) {
        *this = Vec2(x + b.x, y + b.y);
        return *this;
    }
    Fx32 LenSq() const {
        return x * x + y * y;
    }
};

struct R4 {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
};

struct Tbl {
    u8 x0;
    u8 y0;
    u8 x1;
    u8 y1;
    u8 w;
    u8 h;
    u8 pad6[0x1a];
};

struct Anim {
    u16 a[4];
};

struct Spr {
    virtual void f0();
    virtual void Release();
    u8 pad4[0x50 - 0x4];
    Vec2 pos;
};

struct Ent {
    u8 pad0[8];
    u8 *attr;
    u16 f0c;
    u8 type;
    u8 f0f;
};

struct Sim {
    Spr *spr;
    Fx32 speed;
    Fx32 rot;
    Fx32 turn;
    u8 timer;
    u8 target;
    u8 x;
    u8 y;
    u8 dirty;
    u8 pad15[3];
};

struct Obj {
    u8 pad0[0x28];
    Ent e[3];
    Sim s[8];
    u8 pad118[0xc9f4 - 0x118];
    u8 state;
    u8 mode;
    u8 padc9f6[0xc9fa - 0xc9f6];
    u8 c9fa;
    u8 padc9fb[0xca0c - 0xc9fb];
    u8 who;
    u8 ca0d;
};

extern "C" {
extern Tbl gAutopsyOrgans[];
extern Anim data_ov000_0214e4f4[];
extern s16 gSinTable[];
extern Fx32 gAngleZero;
extern Fx32 gAngle360Deg;
extern Fx32 gAngle180Deg;
void CAlienAutopsy_RecolorCut(Obj *, s32, s32, R4);
void CAlienAutopsy_UploadCutTile(Obj *, s32, s32);
void CAlienAutopsy_PickParasiteTarget(Obj *, s32);
void CAlienAutopsy_SetButtonState(Obj *, s32, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetScale(Spr *, Fx32, Fx32, s16);
s32 Random_GetRange(s32, s32);
Fx32 Vec2_Length(const Vec2 *);
void Fx_FromDouble(Fx32 *, double);
s32 Fx_IsGreater(const Fx32 *, Fx32);
void Fx_FromInt(Fx32 *, s32);
Fx32 Fx_Divide(const Fx32 *, Fx32);
void Vec2_Scale(Vec2 *, const Fx32 *);
void Vec2_SetZero(Vec2 *);
}

static inline R4 GetRect(const Tbl *t) {
    R4 r;
    r.x = t->x0 - t->x1;
    r.y = t->y0 - t->y1;
    r.w = t->w;
    r.h = t->h;
    return r;
}

/* The nesting depth of the inline helpers only decides where their temporaries sit in the frame. */
static inline R4 ZeroRect() {
    R4 r = {0, 0, 0, 0};
    return r;
}

static inline R4 ZeroRect2() {
    return ZeroRect();
}

static inline R4 ZeroRect3() {
    return ZeroRect2();
}

static inline R4 ZeroRect4() {
    return ZeroRect3();
}

static inline R4 ZeroRect5() {
    return ZeroRect4();
}

static inline R4 ZeroRect6() {
    return ZeroRect5();
}

static inline R4 ZeroRect7() {
    return ZeroRect6();
}

static inline void DrawRect(Obj *o, R4 rc) {
    s32 x, y;
    s32 x0 = rc.x >> 3;
    s32 y0 = rc.y >> 3;
    s32 w  = (rc.w + 7) >> 3;
    s32 h  = (rc.h + 7) >> 3;
    for (y = 0; y <= h; y++) {
        for (x = 0; x <= w; x++) {
            CAlienAutopsy_UploadCutTile(o, x0 + x, y0 + y);
        }
    }
}

static inline Fx32 Atan2(Fx32 y, Fx32 x) {
    return Fx32(FX_Atan2(y.v, x.v));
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

static inline Fx32 Sin(const u16 &i) {
    return Fx32(gSinTable[(i >> 4) * 2]);
}

static inline Fx32 Cos(const u16 &i) {
    return Fx32(gSinTable[(i >> 4) * 2 + 1]);
}

static inline Fx32 Abs(const Fx32 &a) {
    if (a < Fx32(0)) {
        return -a;
    }
    return a;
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

/* Moves parasite parasiteIndex toward its organ; once there it eats it by 5 per frame up to 0xA00. Without a
 * target it leaves the screen and is destroyed. */
extern "C" void CAlienAutopsy_UpdateParasite(Obj *self, s32 parasiteIndex) {
    Sim *s = &self->s[parasiteIndex];

    if ((self->mode == 6 || self->mode == 7) && self->ca0d == parasiteIndex) {
        return;
    }
    if (self->state > 2) {
        s->dirty  = 0;
        s->target = 3;
    }
    if (s->dirty == 1) {
        Ent *organ = &self->e[s->target];
        if (organ->type != 5 && organ->f0c < 0xa00 && (self->mode != 3 || self->who != s->target)) {
            organ->f0c += 5;
            if (organ->f0c < 0xa00) {
                return;
            }
            organ->f0c = 0xa00;
            if (self->e[s->target].f0f != 0) {
                CAlienAutopsy_RecolorCut(self, s->target, 0, ZeroRect7());
                DrawRect(self, GetRect(&gAutopsyOrgans[self->e[s->target].type]));
            }
            CAlienAutopsy_PickParasiteTarget(self, parasiteIndex);
            return;
        } else {
            CAlienAutopsy_PickParasiteTarget(self, parasiteIndex);
            return;
        }
    }
    if (s->target == 3 || self->e[s->target].type == 5 || self->e[s->target].f0c >= 0xa00 ||
        (self->mode == 3 && self->who == s->target) || self->state > 2) {
        CAlienAutopsy_PickParasiteTarget(self, parasiteIndex);
    }
    if (s->target != 3) {
        Vec2 delta;
        delta.x = Fx32(s->x << 12) - s->spr->pos.x;
        delta.y = Fx32(s->y << 12) - s->spr->pos.y;
        if (delta.LenSq() < Fx32(0xc8000)) {
            s->dirty = 1;
            if (self->c9fa == 0) {
                CAlienAutopsy_SetButtonState(self, 7, 2);
            }
            u32 facing = ((s->rot * Fx32(0x145f)).v >> 12) & 7;
            CActorSprite_SetResource(s->spr, &data_ov000_0214e4f4[facing]);
            if (((facing + 2) & 7) <= 4) {
                CActorSprite_SetScale(s->spr, Fx32(0xe66), Fx32(0xe66), 0);
            } else {
                CActorSprite_SetScale(s->spr, Fx32(-0xe66), Fx32(0xe66), 0);
            }
        } else {
            s->timer--;
            if (s->timer == 0) {
                s->timer       = Random_GetRange(10, Random_GetRange(10, 0x28));
                s->turn        = Fx32(Random_GetRange(0x23, 0xd5));
                Fx32 ang       = Fx32(0x1921) - Atan2(delta.x, delta.y);
                Fx32 angleDiff = Wrap(ang - s->rot);
                if (angleDiff.v > gAngle180Deg.v) {
                    s->turn = -s->turn;
                }
            }
            s->rot = Wrap(s->rot + s->turn);
            u16 a  = (s->rot * Fx32(0x28be)).v;
            s->spr->pos.x += Cos(a) * s->speed;
            s->spr->pos.y += Sin(a) * s->speed;
            CActorSprite_SetScale(s->spr, Fx32(0x1000), Fx32(0x1000), a - 0x4000);
        }
    } else {
        Vec2 delta;
        delta.x = s->spr->pos.x - Fx32(0x80000);
        delta.y = s->spr->pos.y - Fx32(0x60000);
        Fx32 distance;
        distance = Abs(delta.x * delta.x) + Abs(delta.y * delta.y);
        if (distance < Fx32(0x2000)) {
            delta.x = Fx32(0x1000);
            delta.y = Fx32(0);
        } else {
            Norm5(&delta);
        }
        s->spr->pos += delta * s->speed * 2;
        s->rot = Fx32(0x1921) - Atan2(delta.x, delta.y);
        CActorSprite_SetScale(s->spr, Fx32(0x1000), Fx32(0x1000), (s->rot * Fx32(0x28be)).v - 0x4000);
        if (s->spr->pos.x < Fx32(-0x10000) || s->spr->pos.x > Fx32(0x110000) || s->spr->pos.y < Fx32(-0x10000) ||
            s->spr->pos.y > Fx32(0xd0000)) {
            if (s->spr != 0) {
                s->spr->Release();
            }
            s->spr = 0;
        }
    }
}

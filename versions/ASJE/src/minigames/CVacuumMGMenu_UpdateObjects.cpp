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
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    Fx32 operator/(Fx32 b) const {
        return Fx32(FX_Div(v, b.v));
    }
    bool operator>=(Fx32 b) const {
        return v >= b.v;
    }
    bool operator<=(Fx32 b) const {
        return v <= b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Spr {
    virtual void f0();
    virtual void Release();
    u8 pad4[0x10 - 0x4];
    u32 pad10_0 : 8;
    u32 mode : 2;
    u32 pad10_10 : 22;
    u8 pad14[0x50 - 0x14];
    Fx32 x;
    Fx32 y;
};

struct Ent {
    Spr *obj;
    Fx32 angle;
    Fx32 radius;
    Fx32 speed;
    Fx32 f10;
    Fx32 scale;
    u8 used;
    u8 held;
    u16 id;
};

struct Obj {
    u8 pad0[0x24];
    u8 touch;
    u8 pad25;
    u16 sel;
    Ent ent[10];
};

extern "C" {
extern s16 gSinTable[];
s32 Sound_Play(s32);
void CActorSprite_SetPriority(Spr *, s32);
void CActorSprite_SetScale(Spr *, Fx32, Fx32, u16);
}

static inline s32 Idx(const Fx32 &a) {
    return (u16) ((((s64) a.v * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}
static inline Fx32 Sin(Fx32 a) {
    return Fx32(gSinTable[(Idx(a) >> 4) * 2]);
}
static inline Fx32 Cos(Fx32 a) {
    return Fx32(gSinTable[(u32) ((Idx(a) >> 4) * 2 + 1)]);
}

static inline void Release(Obj *o, u8 i) {
    if (o->ent[i].used != 0) {
        o->ent[i].used = 0;
        if (o->ent[i].obj != 0) {
            if (o->ent[i].obj != 0) {
                o->ent[i].obj->Release();
            }
        }
        o->ent[i].obj = 0;
    }
}

/* Spirals the 10 sucked objects toward the center (128, 83), removes those that reach it, and picks up with the
 * stylus (x, y) the one being touched. */
extern "C" void CVacuumMGMenu_UpdateObjects(Obj *self, u16 x, u16 y) {
    Fx32 touchX = Fx32(x << 12);
    Fx32 touchY = Fx32(y << 12);
    u8 i;

    for (i = 0; i < 10; i++) {
        if (!self->ent[i].used) {
            continue;
        }
        if (self->touch && self->sel == 10 && touchX >= self->ent[i].obj->x - self->ent[i].scale * Fx32(0x14000) &&
            touchX <= self->ent[i].obj->x + self->ent[i].scale * Fx32(0x14000) &&
            touchY >= self->ent[i].obj->y - self->ent[i].scale * Fx32(0x14000) &&
            touchY <= self->ent[i].obj->y + self->ent[i].scale * Fx32(0x14000)) {
            Sound_Play(0x16e);
            self->ent[i].held = 1;
            self->sel         = i;
            CActorSprite_SetPriority(self->ent[self->sel].obj, 0);
        }
        if (!self->ent[i].held) {
            self->ent[i].angle += self->ent[i].speed;
            self->ent[i].scale = self->ent[i].radius / Fx32(0x3c000) + Fx32(0x199);
            self->ent[i].speed += Fx32(0xcc);
            self->ent[i].radius -= self->ent[i].f10;
            self->ent[i].obj->x = Cos(self->ent[i].angle * Fx32(0x47)) * self->ent[i].radius + Fx32(0x80000);
            self->ent[i].obj->y = Sin(self->ent[i].angle * Fx32(0x47)) * self->ent[i].radius + Fx32(0x53000);
            CActorSprite_SetScale(self->ent[i].obj, self->ent[i].scale, self->ent[i].scale, 0);
            self->ent[i].obj->mode = 3;
        }
        if (self->ent[i].scale > Fx32(0x199) && self->ent[i].radius > Fx32(0x3000)) {
            continue;
        }
        Release(self, i);
    }
}

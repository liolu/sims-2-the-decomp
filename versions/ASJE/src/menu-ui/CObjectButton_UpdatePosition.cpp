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
    s32 Diff(Fx32 b) const {
        return v - b.v;
    }
    s32 Sum(Fx32 b) const {
        return v + b.v;
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
};

static inline Fx32 ToFx(s32 i) {
    return Fx32(i << 12);
}

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(s32 a, s32 b) {
        x.v = a;
        y.v = b;
    }
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x.Diff(b.x), y.Diff(b.y));
    }
    Vec2 &operator-=(const Vec2 &b) {
        *this = *this - b;
        return *this;
    }
    /* x is passed in already loaded */
    Vec2 Offset(s32 ax, const Vec2 &b) const {
        return Vec2(ax + b.x.v, y.Sum(b.y));
    }
};

struct Door {
    Fx32 pos;
    u8 side;
    u8 floor;
    u8 lo;
    u8 hi;
};

struct House {
    s32 off;
    Fx32 x;
    Fx32 z;
    u8 padc[0x14 - 0xc];
    u8 n;
    u8 pad15[0x1c - 0x15];
    Fx32 floors[1];

    Door *GetDoor(s32 i) {
        return (Door *) ((u8 *) off + (s32) ((u8 *) (n * 4) + (s32) &floors[0])) + i;
    }
};

struct Spr {
    void *vt;
    u32 flags;
    u8 pad8[0x50 - 8];
    Vec2 pos;
    u8 pad58[0x78 - 0x58];
};

struct World {
    u8 pad0[0x140];
    House *house;
};

struct Info {
    u8 pad0[0x30];
    s32 kind;
};

struct Obj : Spr {
    Vec2 grab;
    Vec2 touch;
    u8 pad88[0x90 - 0x88];
    Spr icon;
    s32 w;
    s32 h;
    u8 pad110[0x128 - 0x110];
    World *world;
    u8 pad12c[0x130 - 0x12c];
    Info *info;
    u8 pad134[0x13c - 0x134];
    Vec2 at;
    Vec2 off;
    s32 f14c, f150, f154, f158, f15c, f160, f164;
    u8 f168, f169, f16a, f16b, f16c, f16d, f16e, f16f, f170;
};

/* Computes the on-screen position of the furniture from its cell and the plan scroll cam; hides its footprint when
 * outside the 176x124 view. */
extern "C" void CObjectButton_UpdatePosition(Obj *self, const Vec2 *cam) {
    if (self->f16d == 0) {
        return;
    }
    if (self->f16e == 0) {
        return;
    }
    if (self->f16b != 0) {
        return;
    }
    if (self->f169 != 0 && self->f16a == 0) {
        return;
    }
    if (self->f169 == 0 && self->f16a != 0) {
        return;
    }
    self->at.x = Fx32(self->f14c << 14);
    self->at.y = Fx32(self->f150 << 14);
    if (self->info->kind == 1 && self->f15c >= 0) {
        House *building = self->world->house;
        Door *d         = building->GetDoor(self->f15c);
        switch (d->side) {
            case 0:
                self->at.y = (d->pos - building->z) * Fx32(0x2000) - ToFx(self->h << 3);
                break;
            case 1:
                self->at.x = (d->pos - building->x) * Fx32(0x2000) - ToFx(self->w << 3);
                break;
            case 2:
                self->at.y = (d->pos - building->z) * Fx32(0x2000);
                break;
            case 3:
                self->at.x = (d->pos - building->x) * Fx32(0x2000);
                break;
        }
    }
    self->at -= *cam;
    s32 ax = self->at.x.v;
    s32 x  = ax >> 12;
    s32 y  = self->at.y.v >> 12;
    if (x + (self->w << 3) >= 0 && x <= 0xb0 && y + (self->h << 3) >= 0 && y <= 0x7c) {
        self->icon.pos = self->at.Offset(ax, Vec2(0x28000, 0x18000));
        self->icon.flags |= 1;
        self->pos = self->icon.pos;
    } else {
        self->icon.flags &= ~1;
    }
}

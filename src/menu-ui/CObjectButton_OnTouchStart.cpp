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
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
    bool operator>(Fx32 b) const {
        return v > b.v;
    }
};

struct Vec2 {
    Fx32 x, y;
    Vec2() {}
    Vec2(Fx32 a, Fx32 b) :
        x(a),
        y(b) {}
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
    Vec2(s32 a, s32 b) {
        x.v = a;
        y.v = b;
    }
    Vec2 operator-(const Vec2 &b) const {
        return Vec2(x.Diff(b.x), y.Diff(b.y));
    }
};

struct Cell {
    u16 a, b, c;
};

struct World;

struct Spr {
    void *vt;
    u32 flags;
    u8 pad8[0x50 - 8];
    Vec2 pos;
    u8 pad58[0x78 - 0x58];
    Vec2 grab;
    Vec2 touch;
    u8 pad88[0xa4 - 0x88];
    u32 attr;
    u8 pada8[0x110 - 0xa8];
    Cell cells[4];

    void SetPri(s32 pri) {
        for (s32 j = 0; j < 4; j++) {
            cells[j].c &= ~0xc00;
            cells[j].c |= pri << 10;
        }
    }
};

struct Ui {
    u8 pad0[0x94];
    u8 f94;
};

struct World {
    u8 pad0[0x59];
    u8 f59;
    u8 f5a;
    u8 f5b;
    u8 pad5c[0xe4 - 0x5c];
    Spr *items[14];
    s32 f11c;
    s32 f120;
    Spr *cursor;
    Ui *ui;

    s32 TryLock() {
        s32 r = 0;
        if (f5b == 0) {
            r   = 1;
            f5b = 1;
        }
        return r;
    }
    void HideCursor() {
        cursor->flags &= ~1;
        f5a = 0;
    }
    void LowerAll() {
        for (s32 i = 0; i < 14; i++) {
            Spr *e = items[i];
            e->SetPri(3);
            e->attr = (e->attr & ~0xf000) | 0x9000;
        }
        HideCursor();
    }
};

struct Info {
    u8 pad0[8];
    u16 name;
};

struct Obj : Spr {
    World *world;
    u8 pad12c[0x134 - 0x12c];
    Info *info;
    u8 pad138[0x144 - 0x138];
    Vec2 off;
    s32 f14c, f150, f154, f158, f15c, f160, f164;
    u8 f168, f169, f16a, f16b, f16c, f16d, f16e, f16f, f170;
};

extern "C" {
void Sound_Play(s32);
void Palette_LoadObjFile(s32, s32, s32);
void Text_ClearMapRow(s32, s32, s32);
u8 *Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);

/* Picks up a piece of furniture from the plan or the pocket: plays sound 0x16A, shows its name, remembers its
 * original place and disables the rotate button. */
void CObjectButton_OnTouchStart(Obj *self) {
    self->f16f = 0;
    if (self->f16d == 0) {
        return;
    }
    if (self->f16e == 0) {
        return;
    }
    if (self->f169 == 0 && self->f170 == 0) {
        if (self->touch.x < Fx32(0x28000)) {
            return;
        }
        if (self->touch.x > Fx32(0xd8000)) {
            return;
        }
        if (self->touch.y < Fx32(0x18000)) {
            return;
        }
        if (self->touch.y > Fx32(0x94000)) {
            return;
        }
    }
    self->f170 = 0;
    if (self->world->TryLock() == 0) {
        return;
    }
    Sound_Play(0x16a);
    self->f16f       = 1;
    self->world->f59 = 1;
    self->world->LowerAll();
    self->SetPri(2);
    self->attr = (self->attr & ~0xf000) | 0xb000;
    if (self->f169 != 0 && self->f16e == 0) {
        Palette_LoadObjFile(0x1799, 0x80, 0x10);
        self->world->cursor->pos = self->pos;
        self->world->f5a         = 1;
    } else {
        self->world->cursor->flags &= ~1;
        self->world->f5a = 0;
    }
    u16 nameTextId = self->info->name;
    Text_ClearMapRow(6, 1, 0x18);
    Text_ClearMapRow(6, 2, 0x18);
    Text_DrawLine(1, 0x80, 8, Text_GetString(nameTextId), 1);
    World *w   = self->world;
    w->f11c    = 0;
    w->ui->f94 = 0;
    self->f154 = self->f14c;
    self->f158 = self->f150;
    self->f160 = self->f15c;
    self->off  = self->pos - self->grab;
    self->f16c = 0;
}
}

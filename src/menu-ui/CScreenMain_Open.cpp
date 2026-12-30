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
        x.v = b.x.v;
        y   = b.y;
        return *this;
    }
};

struct Btn {
    void *vt;
    u8 pad4[0x10 - 4];
    s32 f10;
    s32 flags;
    u8 pad18[0x50 - 0x18];
    Vec2 pos;
    u8 pad58[0x90 - 0x58];
    s32 owner;
};

struct Obj {
    u8 pad[8];
    s32 f8;
    s32 fc;
    Btn *a;
    Btn *b;
    Btn *c;
    Btn *d;
};

extern "C" {
Btn *Mem_New(s32 a, s32 b, s32 c);
void IActorStylus_Ctor(Btn *p, u16 id);
void IActorStylus_SetRegionBox(Btn *p, Fx32 a, Fx32 b, Fx32 c, Fx32 d);
void IActorStylus_ShareRegion(Btn *p, Btn *q);
void CActorSprite_SetResource(Btn *p, void *v);
extern u8 CNavButton_vtable[];
extern u8 data_ov014_0214b328[];
extern u8 data_ov014_0214b360[];
extern u8 data_ov014_0214b390[];
extern u8 data_ov014_0214b3e8[];
}

static inline void SetPrio(Btn *s, s32 n) {
    s->flags = (s->flags & ~0xF000) | ((n & 15) << 12);
}

/* Opens the panel home page: creates 4 buttons (1 aspirations, 2 hotel, 3 skills, 4 statistics) laid out in a
 * square. */
extern "C" void CScreenMain_Open(Obj *self) {
    Btn *button;
    s32 panelMenu;

    button = Mem_New(0x94, 0, 4);
    if (button != NULL) {
        panelMenu = self->f8;
        IActorStylus_Ctor(button, 1);
        button->vt    = CNavButton_vtable;
        button->owner = panelMenu;
        button->f10   = (button->f10 & ~0xC00) | 0x400;
    }
    self->a = button;
    SetPrio(self->a, 1);
    IActorStylus_SetRegionBox(self->a, Fx32(0), Fx32(0), Fx32(0x50000), Fx32(0x38000));
    CActorSprite_SetResource(self->a, data_ov014_0214b328);
    self->a->pos = Vec2(0x20000, 0x16000);

    button = Mem_New(0x94, 0, 4);
    if (button != NULL) {
        panelMenu = self->f8;
        IActorStylus_Ctor(button, 2);
        button->vt    = CNavButton_vtable;
        button->owner = panelMenu;
        button->f10   = (button->f10 & ~0xC00) | 0x400;
    }
    self->b = button;
    SetPrio(self->b, 2);
    IActorStylus_ShareRegion(self->b, self->a);
    CActorSprite_SetResource(self->b, data_ov014_0214b360);
    self->b->pos = Vec2(0x88000, 0x16000);

    button = Mem_New(0x94, 0, 4);
    if (button != NULL) {
        panelMenu = self->f8;
        IActorStylus_Ctor(button, 3);
        button->vt    = CNavButton_vtable;
        button->owner = panelMenu;
        button->f10   = (button->f10 & ~0xC00) | 0x400;
    }
    self->c = button;
    SetPrio(self->c, 3);
    IActorStylus_ShareRegion(self->c, self->a);
    CActorSprite_SetResource(self->c, data_ov014_0214b390);
    self->c->pos = Vec2(0x20000, 0x66000);

    button = Mem_New(0x94, 0, 4);
    if (button != NULL) {
        panelMenu = self->f8;
        IActorStylus_Ctor(button, 4);
        button->vt    = CNavButton_vtable;
        button->owner = panelMenu;
        button->f10   = (button->f10 & ~0xC00) | 0x400;
    }
    self->d = button;
    SetPrio(self->d, 4);
    IActorStylus_ShareRegion(self->d, self->a);
    CActorSprite_SetResource(self->d, data_ov014_0214b3e8);
    self->d->pos = Vec2(0x88000, 0x66000);
}

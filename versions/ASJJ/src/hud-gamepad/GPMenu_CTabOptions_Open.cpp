/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

struct Fx32 {
    s32 v;
};

struct Vec2 {
    Fx32 x, y;
};

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(u8 v);
};

struct Spr {
    void *vt;
    u32 f4;
    u8 pad8[0x14 - 8];
    u32 f14;
    u8 pad18[0x50 - 0x18];
    Vec2 pos;
    u8 pad58[0x90 - 0x58];
    void *f90;
    s32 f94;
    s32 f98;
    u8 f9c;
    u8 f9d;
};

struct Obj;

struct Btn {
    void *vt;
    u8 pad4[0x14 - 4];
    u32 f14;
    u8 pad18[0xac - 0x18];
    Obj *owner;
    Spr *fb0;
    u8 fb4;
};

struct Obj {
    u8 pad0[0x18];
    Spr *f18;
    Spr *f1c;
    Spr *f20;
    Btn *f24;
    Btn *f28;
};

extern "C" {
extern u8 GPMenu_CSoundSlider_vtable[];
extern u8 gSoundSliderImages[];
extern GameState *gState;
extern u8 CActorStylusPushbutton_vtable[];
extern u8 data_0211f4c0[];
extern u8 data_0211f4d0[];
extern u8 data_0211f4e0[];
extern Vec2 data_0213e068[];

void Text_SetFont(s32, s32, s32);
s32 Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, s32, s32);
void *Mem_New(s32, s32, s32);
void IActorStylusSlider_Ctor(void *, s32);
void Fx_FromInt(Fx32 *, s32);
void IActorStylus_SetRegionBox(void *, Fx32, Fx32, Fx32, Fx32);
void IActorStylusSlider_SetTrack(void *, u8, Fx32, Fx32, Fx32, Fx32);
void CActorSprite_SetResource(void *, void *);
Spr *CActorSprite_CtorAlloc(void *, s32);
void GPMenu_CSoundSlider_SetPressed(void *, u8);
void IActorStylusSlider_SetRatio(void *, Fx32);
void IActorStylus_Ctor(void *, u16);
void IActorStylus_ShareRegion(void *, void *);
}

struct Frame {
    Fx32 box0[4];
    Fx32 box2[4];
    Fx32 y0;
    Vec2 p1;
    Vec2 p2;
    Fx32 btn0[8];
    Fx32 btn1[8];
};

static inline Btn *MakeBtn(Obj *o, s32 id, s32 y, Fx32 *t) {
    Btn *b = (Btn *) Mem_New(0xb8, 0, 4);
    if (b != 0) {
        IActorStylusSlider_Ctor(b, id);
        b->vt    = GPMenu_CSoundSlider_vtable;
        b->owner = o;
        b->fb4   = 1;
        Fx_FromInt(&t[3], 0xc);
        Fx_FromInt(&t[2], 0xc);
        Fx_FromInt(&t[1], -0xc);
        Fx_FromInt(&t[0], -0xc);
        IActorStylus_SetRegionBox(b, t[0], t[1], t[2], t[3]);
        Fx_FromInt(&t[7], y);
        Fx_FromInt(&t[6], 0xe8);
        Fx_FromInt(&t[5], y);
        Fx_FromInt(&t[4], 0x3e);
        IActorStylusSlider_SetTrack(b, 0, t[4], t[5], t[6], t[7]);
        b->f14 = (b->f14 & ~0xf000) | 0x5000;
        b->f14 = (b->f14 & ~0xc00) | 0x800;
        CActorSprite_SetResource(b, gSoundSliderImages);
        Spr *m = (Spr *) Mem_New(0x74, 0, 4);
        if (m != 0) {
            m = CActorSprite_CtorAlloc(m, id);
        }
        b->fb0      = m;
        b->fb0->f14 = (b->fb0->f14 & ~0xc00) | 0x400;
        GPMenu_CSoundSlider_SetPressed(b, 0);
    }
    return b;
}

static inline Spr *MakeSpr(s32 id, void *anim) {
    Spr *s = (Spr *) Mem_New(0xa0, 0, 4);
    if (s != 0) {
        IActorStylus_Ctor(s, id);
        s->vt  = CActorStylusPushbutton_vtable;
        s->f90 = anim;
        s->f94 = 1;
        s->f98 = 0;
        s->f9c = 1;
        s->f9d = 0;
        ((VA *) s)->f9(s->f9d);
    }
    return s;
}

/* Opens the Options tab: texts, music and sound effect sliders (State+0x2F78, +0x2F74), save, quit and backlight
 * buttons. */
extern "C" void GPMenu_CTabOptions_Open(Obj *self) {
    Frame frame;
    Vec2 *spritePos;
    s32 coord;
    s32 textTile;

    Text_SetFont(3, 0, 0);
    textTile = Text_DrawLine(1, 0x6c, 0xb, Text_GetString(0x72f), 1);
    textTile = Text_DrawLine(textTile, 0x8c, 0x27, Text_GetString(0x40), 1);
    textTile = Text_DrawLine(textTile, 0x8c, 0x41, Text_GetString(0x3d), 1);
    textTile = Text_DrawLine(textTile, 0x80, 0x5c, Text_GetString(0x3e), 1);
    Text_DrawLine(textTile, 0x80, 0x8e, Text_GetString(0x3f), 1);

    self->f24 = MakeBtn(self, 0, 0x79, frame.btn0);
    self->f28 = MakeBtn(self, 1, 0xab, frame.btn1);
    IActorStylusSlider_SetRatio(self->f24, *(Fx32 *) &gState->musicVolume);
    IActorStylusSlider_SetRatio(self->f28, *(Fx32 *) &gState->sfxVolume);

    self->f18       = MakeSpr(0, data_0211f4c0);
    self->f18->f14  = (self->f18->f14 & ~0xc00) | 0x400;
    spritePos       = &self->f18->pos;
    spritePos->x.v  = data_0213e068[0].x.v;
    coord           = data_0213e068[0].y.v;
    frame.y0.v      = coord;
    spritePos->y.v  = coord;
    frame.box0[3].v = 0x10000;
    frame.box0[2].v = 0x10000;
    frame.box0[1].v = -0x10000;
    frame.box0[0].v = -0x10000;
    IActorStylus_SetRegionBox(self->f18, frame.box0[0], frame.box0[1], frame.box0[2], frame.box0[3]);

    self->f1c      = MakeSpr(1, data_0211f4d0);
    self->f1c->f14 = (self->f1c->f14 & ~0xc00) | 0x400;
    spritePos      = &self->f1c->pos;
    coord          = data_0213e068[1].x.v;
    frame.p1.x.v   = coord;
    spritePos->x.v = coord;
    coord          = data_0213e068[1].y.v;
    frame.p1.y.v   = coord;
    spritePos->y.v = coord;
    IActorStylus_ShareRegion(self->f1c, self->f18);

    self->f20       = MakeSpr(2, data_0211f4e0);
    self->f20->f14  = (self->f20->f14 & ~0xc00) | 0x400;
    spritePos       = &self->f20->pos;
    coord           = data_0213e068[2].x.v;
    frame.p2.x.v    = coord;
    spritePos->x.v  = coord;
    coord           = data_0213e068[2].y.v;
    frame.p2.y.v    = coord;
    spritePos->y.v  = coord;
    frame.box2[3].v = 0x12000;
    frame.box2[2].v = 0x12000;
    frame.box2[1].v = 0;
    frame.box2[0].v = 0;
    IActorStylus_SetRegionBox(self->f20, frame.box2[0], frame.box2[1], frame.box2[2], frame.box2[3]);
}

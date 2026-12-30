/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 v;
} C16;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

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
    Vec2(s32 ax, s32 ay) {
        y.v = ay;
        x.v = ax;
    }
    Vec2 &operator=(const Vec2 &b) {
        x = b.x;
        y = b.y;
        return *this;
    }
};

struct Spr {
    u8 pad[4];
    u32 f4;
    u8 pad8[0x10 - 8];
    u32 f10;
    u8 pad14[0x50 - 0x14];
    Fx32 x;
    Fx32 y;
};

struct Msg {
    u8 pad[0x10];
    void *f10;
    u8 pad14[4];
};

struct G {
    u8 pad[0xf8];
    void *f8;
};

struct Obj {
    u8 pad[0x24];
    u8 f24;
    u8 f25;
    u8 pad26[2];
    void *f28;
    u8 f2c;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    void *f30;
    u8 f34;
    u8 f35;
    u8 f36;
    u8 pad37;
    Spr *s38;
    Spr *s3c;
    Spr *s40;
    Spr *s44;
    Spr *s48;
    u8 f4c;
    u8 f4d;
    u8 f4e;
    u8 pad4f[3];
    u8 f52;
    u8 pad53;
    u16 f54;
    u16 f56;
    u8 f58;
    u8 pad59;
    u16 f5a;
    u8 f5c;
    u8 f5d;
    u8 f5e;
    u8 f5f;
    u8 f60;
};

extern "C" {
extern s32 gScreen;
extern C16 data_02134e78;
extern C16 data_02124c74[];
extern C16 data_02124c68[];
extern u8 data_02124c70[];
extern u8 data_02124c6c[];
extern u8 data_02134e7c[];
extern u16 data_02124c50;
extern u8 data_02134e9c[];
extern u8 data_02134e8c[];
extern u8 data_02134e84[];
extern u8 data_02134e94[];
extern G *gWorld;

void Screen_SetVideoModeAndReset(s32);
void Bg_ResetAllLayers(void);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, C16);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
Spr *Mem_New(s32, s32, s32);
Spr *CActorSprite_CtorAlloc(Spr *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);
void CActorSprite_PlayAnimScript(Spr *, u16, s32);
void CCrimeControllerParams_Ctor(Msg *);
void Actor_PushController(void *, s32, Msg *, s32);
void ControllerParams_Dtor(Msg *);

static inline void Show(s32 bg, s32 id, s32 fl) {
    U16Pair p;
    U8Quad q;
    u8 *pb;
    u16 *ph;
    pb    = (u8 *) &q;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    ph    = (u16 *) &p;
    ph[0] = 0;
    ph[1] = 0;
    Bg_LoadFile(bg, id, 1, 0, 0, 0x100, p, q, fl);
}

static inline void ShowZ(s32 bg, s32 id, s32 fl) {
    Show(bg, id, fl);
}

static inline void Show2(s32 bg, s32 id, U16Pair &p, s32 x, s32 y, s32 fl) {
    U8Quad q;
    u8 *pb;
    pb    = (u8 *) &q;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    p.a   = x;
    p.b   = y;
    Bg_LoadFile(bg, id, 1, 0, 0, 0x100, p, q, fl);
}

static inline void ShowXY(s32 bg, s32 id, s32 x, s32 y, s32 fl) {
    U16Pair p;
    Show2(bg, id, p, x, y, fl);
}

static inline void MakeA(Spr **pp, Vec2 pos) {
    Spr *s = Mem_New(0x74, 0, 4);
    if (s != 0) {
        s = CActorSprite_CtorAlloc(s, 0);
    }
    *pp = s;
    CActorSprite_SetPaletteSlot(*pp, 1);
    (*pp)->f10 |= 0x2000;
    CActorSprite_SetResource(*pp, data_02134e7c);
    (*pp)->x.v = pos.x.v;
    (*pp)->y.v = pos.y.v;
    CActorSprite_SetPriority(*pp, 1);
    CActorSprite_PlayAnimScript(*pp, data_02124c50, 0);
    (*pp)->f4 |= 0x10;
}

static inline void Make(Spr **pp, s32 pal, void *anim, Fx32 px, Fx32 py, s32 prio) {
    Spr *s = Mem_New(0x74, 0, 4);
    if (s != 0) {
        s = CActorSprite_CtorAlloc(s, 0);
    }
    *pp = s;
    CActorSprite_SetPaletteSlot(*pp, pal);
    CActorSprite_SetResource(*pp, anim);
    (*pp)->x.v = px.v;
    (*pp)->y.v = py.v;
    CActorSprite_SetPriority(*pp, prio);
}

static inline void Toggle(void) {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

/* Opens the crime-fighting screen: background 0xF64, buttons, help and exit icons, then gives the hero controller
 * 0x32, which reads the shared state at +0x58. */
void CCrimeMGMenu_Start(Obj *self) {
    C16 control = data_02134e78;
    void *hero;

    Screen_SetVideoModeAndReset(0);
    Bg_ResetAllLayers();
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(3, control);
    Bg_ClearLayerWithTile(3, 0);
    ShowZ(3, 0xf64, 0);
    Bg_SetControl(2, data_02124c74[1]);
    Bg_ClearLayerWithTile(2, 0);
    Bg_SetControl(2, data_02124c74[0]);
    Bg_ClearLayerWithTile(2, 0);
    ShowXY(2, 0xf83, 8, 0, 1);
    Bg_SetControl(1, data_02124c68[1]);
    Bg_ClearLayerWithTile(1, 0);
    Bg_SetControl(1, data_02124c68[0]);
    Bg_ClearLayerWithTile(1, 0);
    ShowXY(1, 0xf6b, 8, 14, 1);
    self->f24 = 0;
    self->f25 = 0;
    self->f28 = data_02124c70;
    self->f2c = 0;
    self->f2d = 0;
    self->f2e = 0;
    self->f2f = 0;
    self->f30 = data_02124c6c;
    self->f34 = 0;
    self->f35 = 0;
    MakeA(&self->s38, Vec2(0x80000, 0x60000));
    self->f36 = 0;
    Make(&self->s3c, 0, data_02134e9c, Fx32(0xd0000), Fx32(0x10000), 0);
    Make(&self->s40, 1, data_02134e8c, Fx32(0xd0000), Fx32(0x10000), 0);
    self->s40->f4 &= ~1;
    Make(&self->s44, 0, data_02134e84, Fx32(0x10000), Fx32(0x10000), 0);
    Make(&self->s48, 1, data_02134e94, Fx32(0x10000), Fx32(0x10000), 0);
    self->s48->f4 &= ~1;
    self->f4c = 0;
    self->f4d = 0;
    self->f4e = 0;
    self->f54 = 0;
    self->f56 = 0;
    self->f52 = 0;
    self->f58 = 0;
    self->f5a = 0;
    self->f5e = 0;
    self->f5d = 0;
    self->f5c = 0;
    self->f5f = 0;
    self->f60 = 0;
    Toggle();
    hero = gWorld->f8;
    if (hero != 0) {
        Msg m;
        CCrimeControllerParams_Ctor(&m);
        m.f10 = &self->f58;
        Actor_PushController(hero, 0x32, &m, 0);
        ControllerParams_Dtor(&m);
    }
    Toggle();
}
}

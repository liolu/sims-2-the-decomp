/* compiler: 1.2/sp2p3 */
#include "game.h"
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

struct VB {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
};

struct Thing {
    u8 pad[4];
    u32 f4;
    u8 pad8[0xe0 - 8];
    VB vb;
};

struct Mdl {
    u8 pad[0x1c];
    Thing *f1c;
};

struct G {
    u8 pad[0xf8];
    Mdl *f8;
};

struct Spr {
    u8 pad[4];
    u32 f4;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

struct Obj {
    u8 pad[0x24];
    u8 f24;
    u8 f25;
    u8 f26;
    u8 f27;
    u8 pad28[0x4c - 0x28];
    s32 f4c;
    u8 f50;
    u8 pad51;
    u16 f52;
    u16 f54;
    u8 pad56;
    s8 f57;
    Spr *s58;
    Spr *s5c;
    Spr *s60;
    Spr *s64;
    Spr *s68;
    Spr *s6c;
    Spr *s70;
    s8 f74;
    u8 pad75[3];
    Spr *s78;
    Spr *s7c;
    Spr *s80;
    Spr *s84;
    u8 f88;
    u8 f89;
    u8 f8a;
    u8 f8b;
    u8 f8c;
    u8 f8d;
    u8 f8e;
    u8 f8f;
    u8 f90;
    char names[40][50];
    u8 f861;
};

typedef struct {
    u8 b[0x34];
} Slot34;

extern "C" {
extern s32 gScreen;
extern Slot34 gActorLists[];
extern GameState *gState;
extern G *gWorld;
extern C16 data_0213196c;
extern C16 data_02131974;
extern C16 data_02131970;
extern C16 data_02131968;
extern u8 data_02131990[];
extern u8 data_02131980[];
extern u8 data_02131988[];
extern u8 data_021319b8[];
extern u8 data_02131978[];
extern u8 data_02131998[];
extern u8 data_021319a0[];
extern u8 data_021319a8[];
extern u8 data_021319b0[];
extern u8 data_021319c0[];
extern u8 data_021319c8[];
extern char data_02131a14[];
extern u16 data_0211e4c4;
extern u16 data_0211e4c0;

s32 Sound_Play(s32);
void ActorList_DestroyAll(Slot34 *);
void Actor_PlayAnim(Mdl *, s32, s32, s32, s32);
void State_SetInputLock(Mdl *, s32, s32);
void *Mem_New(s32, s32, s32);
Thing *CActorObject_CtorFromId(void *, s32);
void Bg_ResetAllLayers(void);
void Screen_SetVideoModeAndReset(s32);
void Screen_SetDisplayBits(s32);
void Bg_SetControl(s32, C16);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void Text_SetLayer(C16);
void Bg_ClearLayerWithTile(s32, s32);
void Text_LoadInkPalettes(s32, s32, s32, s32, s32);
void Screen_SetBlendPlanes(s32, s32);
void Screen_SetBlendAlpha(s32, s32);
Spr *CActorSprite_CtorAlloc(void *, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);
void CActorSprite_SetResource(Spr *, void *);
void CActorSprite_SetPriority(Spr *, s32);
void CActorSprite_PlayAnimScript(Spr *, u16, s32);
void Mem_Set(void *, s32, s32);
int sprintf(char *, const char *, ...);

static inline void Show(s32 bg, s32 id, s32 sc) {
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
    Bg_LoadFile(bg, id, 1, 0, 0, sc, p, q, 0);
}

static inline void ShowZ(s32 bg, s32 id, s32 sc) {
    Show(bg, id, sc);
}

static inline void Toggle(void) {
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

/* Takes out the phone: animation 0xC5 and object 0xFD in the player's hand, controls locked, backgrounds 0x970,
 * 0x971 and 0x976, key sprites, home page or received message. */
void CCellphoneMenu_Start(Obj *self) {
    struct {
        C16 a;
        C16 b;
        C16 c;
        C16 d;
    } f;
    Thing *phoneActor;
    Spr *sprite;
    u16 anim;
    u8 i;

    self->f25        = 1;
    self->f4c        = Sound_Play(0xe7);
    gState->unk_303C = 1;
    gState->unk_3038 = 0;
    ActorList_DestroyAll(&gActorLists[gScreen]);
    Toggle();
    Actor_PlayAnim(gWorld->f8, 0xc5, 0, 1, 0);
    State_SetInputLock(gWorld->f8, 1, 0);
    phoneActor = (Thing *) Mem_New(0x214, 3, 4);
    if (phoneActor != 0) {
        phoneActor = CActorObject_CtorFromId(phoneActor, 0xfd);
    }
    gWorld->f8->f1c = phoneActor;
    gWorld->f8->f1c->f4 &= ~4;
    gWorld->f8->f1c->vb.f7();
    Toggle();
    f.a = data_0213196c;
    f.b = data_02131974;
    f.c = data_02131970;
    f.d = data_02131968;
    Bg_ResetAllLayers();
    Screen_SetVideoModeAndReset(0);
    Screen_SetDisplayBits(0x1000);
    Bg_SetControl(2, f.d);
    ShowZ(2, 0x971, 0x100);
    Bg_SetControl(3, f.c);
    ShowZ(3, 0x970, 0x10);
    Bg_SetControl(0, f.a);
    ShowZ(0, 0x976, 0x100);
    Bg_SetControl(1, f.b);
    Text_SetLayer(*(C16 *) &f.b);
    Bg_ClearLayerWithTile(1, 0);
    Text_LoadInkPalettes(0, 4, 6, 0x2e, 0);
    if (self->f24 != 0) {
        self->f88 = 1;
    } else {
        self->f88 = 0;
    }
    self->f50 = 0;
    Screen_SetBlendPlanes(1, 0x1e);
    self->f52 = 0;
    self->f54 = 0;
    Screen_SetBlendAlpha((u16) (0x10 - self->f52), self->f52);

    sprite = (Spr *) Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s78 = sprite;
    CActorSprite_SetPaletteSlot(self->s78, 4);
    CActorSprite_SetResource(self->s78, data_02131990);
    self->s78->f4 |= 0x10;
    CActorSprite_SetPriority(self->s78, 1);
    self->s78->x = Fx32(0x20000);
    self->s78->y = Fx32(0x3a000);
    anim         = data_0211e4c4;
    CActorSprite_PlayAnimScript(self->s78, anim, 0);
    self->s78->f4 &= ~1;

    sprite = (Spr *) Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s7c = sprite;
    CActorSprite_SetPaletteSlot(self->s7c, 4);
    CActorSprite_SetResource(self->s7c, data_02131980);
    self->s7c->f4 |= 0x10;
    CActorSprite_SetPriority(self->s7c, 1);
    self->s7c->x = Fx32(0x20000);
    self->s7c->y = Fx32(0x60000);
    CActorSprite_PlayAnimScript(self->s7c, anim, 0);
    self->s7c->f4 &= ~1;

    sprite = (Spr *) Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s80 = sprite;
    CActorSprite_SetPaletteSlot(self->s80, 5);
    CActorSprite_SetResource(self->s80, data_02131988);
    CActorSprite_SetPriority(self->s80, 0);
    self->s80->x = Fx32(0xed000);
    self->s80->y = Fx32(0x11000);

    sprite = (Spr *) Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s84 = sprite;
    CActorSprite_SetPaletteSlot(self->s84, 6);
    CActorSprite_SetResource(self->s84, data_021319b8);
    CActorSprite_SetPriority(self->s84, 0);
    self->s84->x = Fx32(0xed000);
    self->s84->y = Fx32(0x11000);
    self->s84->f4 &= ~1;

    sprite = (Spr *) Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s58 = sprite;
    CActorSprite_SetPaletteSlot(self->s58, 1);
    CActorSprite_SetResource(self->s58, data_02131978);
    self->s58->f4 |= 0x10;
    CActorSprite_SetPriority(self->s58, 1);
    self->s58->x = Fx32(0x2e000);
    self->s58->y = Fx32(0x19000);
    CActorSprite_PlayAnimScript(self->s58, data_0211e4c0, 0);

    sprite = (Spr *) Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s5c = sprite;
    CActorSprite_SetPaletteSlot(self->s5c, 2);
    CActorSprite_SetResource(self->s5c, data_02131998);
    self->s5c->f4 |= 1;
    CActorSprite_SetPriority(self->s5c, 1);
    self->s5c->x = Fx32(0x8000);
    self->s5c->y = Fx32(0x88000);

    sprite = (Spr *) Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s60 = sprite;
    CActorSprite_SetPaletteSlot(self->s60, 3);
    CActorSprite_SetResource(self->s60, data_021319a0);
    self->s60->f4 &= ~1;
    CActorSprite_SetPriority(self->s60, 1);
    self->s60->x = Fx32(0x8000);
    self->s60->y = Fx32(0x88000);

    sprite = (Spr *) Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s64 = sprite;
    CActorSprite_SetPaletteSlot(self->s64, 2);
    CActorSprite_SetResource(self->s64, data_021319a8);
    self->s64->f4 |= 1;
    CActorSprite_SetPriority(self->s64, 1);
    self->s64->x = Fx32(0x58000);
    self->s64->y = Fx32(0x90000);

    sprite = (Spr *) Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s68 = sprite;
    CActorSprite_SetPaletteSlot(self->s68, 3);
    CActorSprite_SetResource(self->s68, data_021319b0);
    self->s68->f4 &= ~1;
    CActorSprite_SetPriority(self->s68, 1);
    self->s68->x = Fx32(0x58000);
    self->s68->y = Fx32(0x90000);

    sprite = (Spr *) Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s6c = sprite;
    CActorSprite_SetPaletteSlot(self->s6c, 2);
    CActorSprite_SetResource(self->s6c, data_021319c0);
    self->s6c->f4 |= 1;
    CActorSprite_SetPriority(self->s6c, 1);
    self->s6c->x = Fx32(0xa8000);
    self->s6c->y = Fx32(0x88000);

    sprite = (Spr *) Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->s70 = sprite;
    CActorSprite_SetPaletteSlot(self->s70, 3);
    CActorSprite_SetResource(self->s70, data_021319c8);
    self->s70->f4 &= ~1;
    CActorSprite_SetPriority(self->s70, 1);
    self->s70->x = Fx32(0xa8000);
    self->s70->y = Fx32(0x88000);

    self->f74  = -1;
    self->f89  = 0;
    self->f8a  = 0;
    self->f861 = 1;
    self->f8b  = 0x3c;
    self->f8c  = 0;
    self->f8d  = 0;
    self->f8e  = 0;
    self->f8f  = 0;
    self->f90  = 1;
    self->f57  = -1;
    for (i = 0; i < 40; i++) {
        Mem_Set(self->names[i], 0, 0x32);
        sprintf(self->names[i], data_02131a14, i);
    }
    self->f26 = 0;
    self->f27 = 0;
}
}

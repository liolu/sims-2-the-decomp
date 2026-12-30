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

struct Spr {
    u8 pad[4];
    u32 f4;
    u8 pad8[0x50 - 8];
    Fx32 x;
    Fx32 y;
};

struct Touch {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 pad[0x29];
    u16 x;
    u16 y;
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
    u8 pad4f;
    s16 f50;
    u8 f52;
    u8 pad53;
    u16 f54;
    u16 f56;
    u8 f58;
    u8 pad59;
    s16 f5a;
    u8 f5c;
    u8 f5d;
    u8 f5e;
    u8 f5f;
    u8 f60;
    u8 f61;
};

extern "C" {
extern u16 data_02124780;
extern u16 data_02124790;
extern u16 data_02124788;
extern u16 data_02124784;
extern u16 data_0212477c;
extern C16 data_0212478c;
extern Touch *gStylus;
extern s32 gPad;
extern s32 gGame;

s32 FX_Div(s32, s32);
void Sound_Play(s32);
void CActorSprite_PlayAnimScript(Spr *, u16, s32);
void CCrimeMGMenu_SetButtonAnim(Obj *, s32, s32);
void Bg_SetControl(s32, C16);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_LoadFileWithControl(C16, u16, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void Bg_DrawTileFrame(s32, s32, s32, s32, s32, s32, s32);
void Text_SetFont(s32, s32, s32);
void Text_SetLayer(C16);
void Text_SetLineHeight(s32);
s32 Text_GetString(s32);
void Text_DrawWrapped(s32, s32, s32, s32, s32, s32);
void Bg_SetScrollX(s32, s32);
void Bg_SetScrollY(s32, s32);
void Input_ClearKeys(s32);
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
void CCrimeMGMenu_DrawScareButton(Obj *);
void CCrimeMGMenu_DrawArrestButton(Obj *);
void Bg_ClearLayer(s32);
}

static inline Fx32 FxDiv(const Fx32 &a, Fx32 b) {
    return Fx32(FX_Div(a.v, b.v));
}

static inline Fx32 FxMul(const Fx32 &a, Fx32 b) {
    return Fx32((s32) (((s64) a.v * b.v + 0x800) >> 12));
}

static inline void Show(const C16 &c) {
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
    Bg_LoadFileWithControl(c, 0xf7a, 1, 0, 0, 0, 0x10, p, q, 3);
}

static inline void Open(Obj *o, s32 id) {
    if (o->f4d == 0) {
        C16 c = data_0212478c;
        Bg_SetControl(0, c);
        Bg_ClearLayerWithTile(0, 0);
        Show(c);
        Bg_DrawTileFrame(0, 1, 0, 0, 0, 0x12, 0x12);
        Text_SetFont(3, 0, -1);
        Text_SetLayer(c);
        Text_SetLineHeight(0xc);
        Text_DrawWrapped(10, 8, 8, 0x80, Text_GetString(id), 0);
        Bg_SetScrollX(0, -0x380000);
        Bg_SetScrollY(0, -0x200000);
    }
    o->f4c = 1;
    o->f4e = 1;
    o->f4d = 1;
}

/* Handles the scare, "Ratarang" (dragging gives an angle from -90 to 90 at +0x5A) and subdue buttons, the help
 * (texts 0x683 to 0x685) and the exit. */
extern "C" void CCrimeMGMenu_Update(Obj *self) {
    Spr *sprite;
    s32 ratX;
    s32 ratY;

    switch (self->f58) {
        case 1:
            self->f58 = 2;
            break;
        case 3:
            self->f58 = 0;
            if (self->f61 != 0) {
                Sound_Play(0x170);
                CActorSprite_PlayAnimScript(self->s38, data_02124780, 0);
                self->f36 = 3;
            } else {
                Sound_Play(0x171);
                CActorSprite_PlayAnimScript(self->s38, data_02124790, 0);
                self->f36 = 4;
            }
            break;
    }
    if (self->f5c != 0 && self->f2c == 0) {
        if (self->f2d != 1 && self->f2d != 2) {
            CCrimeMGMenu_SetButtonAnim(self, 0, 1);
        } else {
            CCrimeMGMenu_SetButtonAnim(self, 0, 2);
        }
    }
    if (self->f5e != 0 && self->f34 == 0) {
        if (self->f35 != 1 && self->f35 != 2) {
            CCrimeMGMenu_SetButtonAnim(self, 1, 1);
        } else {
            CCrimeMGMenu_SetButtonAnim(self, 1, 2);
        }
    }
    if (self->f5d != 0) {
        sprite = self->s38;
        if (sprite->f4 & 0x400000) {
            if (self->f36 != 1 && self->f36 != 2) {
                CActorSprite_PlayAnimScript(sprite, data_02124788, 0);
                self->f36 = 1;
            } else {
                CActorSprite_PlayAnimScript(sprite, data_02124784, 0);
                self->f36 = 2;
            }
        }
    } else if (self->f36 != 3 && self->f36 != 4) {
        CActorSprite_PlayAnimScript(self->s38, data_0212477c, 0);
        self->f36 = 0;
    }
    self->f5f = 0;
    self->f60 = 0;
    if (gStylus->b4 && self->f4c != 0 && self->f4d == 0) {
        self->f54 = gStylus->x;
        self->f56 = gStylus->y;
        if (self->f54 > 0x5d && self->f54 < 0xa2 && self->f56 > 0xc && self->f56 < 0x39) {
            Open(self, 0x683);
        } else if (self->f54 > 0x5d && self->f54 < 0xa2 && self->f56 > 0x86 && self->f56 < 0xb3) {
            Open(self, 0x685);
        } else {
            ratX = self->s38->x.v >> 12;
            if (self->f54 > ratX - 0x30 && self->f54 < ratX + 0x30 && self->f56 > (ratY = self->s38->y.v >> 12) - 0x1c &&
                self->f56 < ratY + 0x1c) {
                Open(self, 0x684);
            } else if (self->f54 > 0x10 && self->f54 < 0x30 && self->f56 > 0x10 && self->f56 < 0x30) {
                self->s48->f4 &= ~1;
                self->s44->f4 |= 1;
                Input_ClearKeys(gPad);
                self->f4c = 0;
            }
        }
    } else if (gStylus->b4 && self->f4c == 0) {
        self->f54 = gStylus->x;
        self->f56 = gStylus->y;
        if (self->f54 > 0xd0 && self->f54 < 0xf0 && self->f56 > 0x10 && self->f56 < 0x30) {
            Sound_Play(0x171);
            self->s3c->f4 &= ~1;
            self->s40->f4 |= 1;
            Input_ClearKeys(gPad);
            Game_OpenMenu(gGame, 0xc, 1, 0, 0, 0);
            return;
        }
        if (self->f54 > 0x5d && self->f54 < 0xa2 && self->f56 > 0xc && self->f56 < 0x39) {
            if (self->f5c != 0) {
                CCrimeMGMenu_SetButtonAnim(self, 0, 3);
                self->f5f = 1;
                Sound_Play(0x170);
            } else {
                Sound_Play(0x171);
                CCrimeMGMenu_SetButtonAnim(self, 0, 4);
            }
        } else if (self->f54 > 0x5d && self->f54 < 0xa2 && self->f56 > 0x86 && self->f56 < 0xb3) {
            if (self->f5e != 0) {
                CCrimeMGMenu_SetButtonAnim(self, 1, 3);
                self->f60 = 1;
                Sound_Play(0x170);
            } else {
                Sound_Play(0x171);
                CCrimeMGMenu_SetButtonAnim(self, 1, 4);
            }
        } else {
            ratX = self->s38->x.v >> 12;
            if (self->f54 > ratX - 0x30 && self->f54 < ratX + 0x30 && self->f56 > (ratY = self->s38->y.v >> 12) - 0x1c &&
                self->f56 < ratY + 0x1c) {
                self->f50 = ratX - self->f54;
                self->f52 = 1;
                self->f58 = 1;
            } else if (self->f54 > 0x10 && self->f54 < 0x30 && self->f56 > 0x10 && self->f56 < 0x30) {
                self->s44->f4 &= ~1;
                self->s48->f4 |= 1;
                Input_ClearKeys(gPad);
                self->f4c = 1;
            }
        }
    } else if (gStylus->b2 && self->f4c == 0) {
        self->f54 = gStylus->x;
        self->f56 = gStylus->y;
        if (self->f52 != 0) {
            if (self->f54 + self->f50 < 0x2f) {
                self->f54 = 0x2f - self->f50;
            }
            if (self->f54 + self->f50 > 0xcf) {
                self->f54 = 0xcf - self->f50;
            }
            self->s38->x = Fx32((self->f50 + self->f54) << 12);
            self->f5a    = self->s38->x.v >> 12;
            self->f5a -= 0x2f;
            self->f5a = (FxMul(FxDiv(Fx32(self->f5a << 12), Fx32(0xa0000)), Fx32(0xb4000)).v >> 12) - 0x5a;
        }
    } else if (gStylus->b5 && self->f4c == 0 && self->f52 != 0) {
        self->f61    = 0;
        self->f52    = 0;
        self->f58    = 3;
        self->s38->x = Fx32(0x80000);
    }
    sprite = self->s38;
    if (sprite->f4 & 0x400000) {
        switch (self->f36) {
            case 1:
            case 2:
                if (self->f5c == 0) {
                    CActorSprite_PlayAnimScript(sprite, data_0212477c, 0);
                    self->f36 = 0;
                }
                break;
            case 3:
            case 4:
                CActorSprite_PlayAnimScript(sprite, data_0212477c, 0);
                self->f36 = 0;
                break;
        }
    }
    CCrimeMGMenu_DrawScareButton(self);
    CCrimeMGMenu_DrawArrestButton(self);
    if (gStylus->b4 && self->f4d != 0 && self->f4c != 0 && self->f4e == 0) {
        Bg_ClearLayer(0);
        self->f4c = 0;
        self->f4d = 0;
        self->s48->f4 &= ~1;
        self->s44->f4 |= 1;
    }
    if (self->f4e != 0) {
        self->f4e = 0;
    }
}

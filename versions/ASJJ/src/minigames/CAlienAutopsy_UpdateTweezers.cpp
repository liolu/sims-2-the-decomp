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
    Fx32 operator+(Fx32 b) const {
        return Fx32(v + b.v);
    }
    Fx32 operator-(Fx32 b) const {
        return Fx32(v - b.v);
    }
    Fx32 operator*(Fx32 b) const {
        return Fx32((s32) (((s64) v * b.v + 0x800) >> 12));
    }
    bool operator<(Fx32 b) const {
        return v < b.v;
    }
};

struct Vec2 {
    Fx32 x;
    Fx32 y;
    Vec2() :
        x(0),
        y(0) {}
    Fx32 LenSq() const {
        return x * x + y * y;
    }
};

struct Spr {
    virtual void f0();
    virtual void Release();
    volatile u32 flags;
    u8 pad8[0x10 - 0x8];
    u32 pad10_0 : 8;
    u32 mode : 2;
    u32 pad10_10 : 22;
    u8 pad14[0x50 - 0x14];
    Fx32 x;
    Fx32 y;
};

struct Layout {
    Spr **objs;
};

struct Touch {
    u8 b0 : 4;
    u8 press : 1;
    u8 release : 1;
    u8 b6 : 2;
    u8 pad1[0x2a - 1];
    u16 x;
    u16 y;
};

struct Sim {
    Spr *spr;
    s32 f4;
    Fx32 rot;
    s32 fc;
    u8 f10;
    u8 target;
    u8 x;
    u8 y;
    u8 dirty;
    u8 pad15[3];
};

struct Obj {
    u8 pad0[0x24];
    Layout *lay;
    u8 pad28[0x58 - 0x28];
    Sim s[8];
    u8 pad118[0xc9f4 - 0x118];
    u8 c9f4;
    u8 c9f5;
    u8 padc9f6[0xc9fd - 0xc9f6];
    u8 c9fd[2];
    u8 padc9ff;
    u8 ca00;
    u8 padca01[0xca0d - 0xca01];
    u8 ca0d;
};

struct Anims {
    u16 a[12];
};

extern "C" {
extern Touch *gStylus;
extern u8 data_ov000_0214e4ac[];
extern u8 data_ov000_0214e4b4[];
extern u8 data_ov000_0214e4bc[];
extern u16 data_ov000_0214e4c4[];
s32 Stylus_IsInRect(Touch *, void *, s32, s32);
void CActorSprite_PlayAnimScript(Spr *, u16, s32);
void CActorSprite_StartScaleTween(Spr *, Fx32, Fx32, s32);
void CActorSprite_SetScale(Spr *, Fx32, Fx32, s16);
s32 Sound_Play(s32);
void CActorSprite_SetFrame(Spr *, s32);
void CActorSprite_SetPriority(Spr *, s32);
void CActorSprite_FreeAffine(Spr *);
void CAlienAutopsy_SetButtonState(Obj *, s32, s32);
void CActorSprite_SetResource(Spr *, void *);

/* Tool 2, the tweezers: catches a parasite, follows the stylus and eliminates it if dropped in area
 * data_ov000_0214e4bc; elsewhere it escapes. */
void CAlienAutopsy_UpdateTweezers(Obj *self) {
    Touch *stylus = gStylus;
    u16 x         = stylus->x;
    u16 y         = stylus->y;

    switch (self->c9f5) {
        case 6: {
            Sim *s = &self->s[self->ca0d];
            if (stylus->release) {
                if (Stylus_IsInRect(stylus, data_ov000_0214e4bc, 1, 0) != 0) {
                    self->lay->objs[12]->flags &= ~0x400000;
                    CActorSprite_PlayAnimScript(self->lay->objs[12], data_ov000_0214e4c4[11], 0);
                    CActorSprite_StartScaleTween(s->spr, Fx32(0x800), Fx32(0x800), 5);
                    Sound_Play(0xe9);
                    self->c9f5 = 7;
                } else {
                    if (Stylus_IsInRect(gStylus, data_ov000_0214e4b4, 1, 0) != 0) {
                        CActorSprite_SetFrame(self->lay->objs[3], 1);
                        self->c9fd[0] = 0x1e;
                        Sound_Play(0x171);
                    }
                    CActorSprite_SetPriority(s->spr, 2);
                    CActorSprite_FreeAffine(s->spr);
                    self->lay->objs[12]->flags &= ~1;
                    CAlienAutopsy_SetButtonState(self, 9, 0);
                    self->ca0d = 8;
                    self->c9f5 = 0;
                }
            } else {
                s->spr->x              = Fx32(x << 12);
                s->spr->y              = Fx32(y << 12);
                self->lay->objs[12]->x = Fx32(x << 12);
                self->lay->objs[12]->y = Fx32(y << 12);
                if ((self->lay->objs[12]->flags & 0x400000) == 0x400000) {
                    self->lay->objs[12]->flags &= ~0x400000;
                    CActorSprite_PlayAnimScript(self->lay->objs[12], data_ov000_0214e4c4[9], 0);
                }
            }
            break;
        }
        case 7:
            if ((self->lay->objs[12]->flags & 0x400000) == 0x400000) {
                Sim *s = &self->s[self->ca0d];
                if (s->spr != 0) {
                    s->spr->Release();
                }
                s->spr = 0;
                self->lay->objs[12]->flags &= ~1;
                CAlienAutopsy_SetButtonState(self, 9, 0);
                self->ca0d = 8;
                self->c9f5 = 0;
            }
            break;
        case 0:
            if (stylus->press) {
                Sim *s     = self->s;
                s32 fixedX = x << 12;
                s32 fixedY = y << 12;
                s32 i;
                for (i = 0; i < 8; i++, s++) {
                    if (s->spr != 0) {
                        Vec2 delta;
                        delta.x = Fx32(fixedX) - s->spr->x;
                        delta.y = Fx32(fixedY) - s->spr->y;
                        if (delta.LenSq() < Fx32(0x90000)) {
                            self->ca00 = 1;
                            self->ca0d = i;
                            CActorSprite_SetResource(s->spr, data_ov000_0214e4ac);
                            CActorSprite_SetPriority(s->spr, 0);
                            s->dirty = 0;
                            CActorSprite_SetScale(s->spr, Fx32(0x1000), Fx32(0x1000), (s->rot * Fx32(0x28be)).v - 0x4000);
                            CActorSprite_StartScaleTween(s->spr, Fx32(0x1800), Fx32(0x1800), 5);
                            s->spr->mode = 3;
                            s->spr->x    = Fx32(fixedX);
                            s->spr->y    = Fx32(fixedY);
                            self->c9f5   = 6;
                            CActorSprite_PlayAnimScript(self->lay->objs[12], data_ov000_0214e4c4[10], 0);
                            self->lay->objs[12]->flags |= 0x11;
                            self->lay->objs[12]->x = Fx32(fixedX);
                            self->lay->objs[12]->y = Fx32(fixedY);
                            CAlienAutopsy_SetButtonState(self, 9, 2);
                            Sound_Play(0xe8);
                            break;
                        }
                    }
                }
            }
            break;
    }
}
}

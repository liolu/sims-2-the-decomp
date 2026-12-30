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

struct Pt {
    u16 x;
    u16 y;
};

struct Ent {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
};

struct St {
    u8 pad[0x18];
    s32 mode;
    u8 pad1c[0xc4 - 0x1c];
    s32 fc4;
};

struct G {
    St *s;
    Ent e[3];
    u8 f10;
    u8 f11;
    u8 f12;
};

struct Spr {
    u8 pad[4];
    u32 flags;
    u8 pad8[8];
    Fx32 f10;
};

struct O {
    u8 pad[0x24];
    Spr **spr;
    u8 pad28[0x10];
    Spr *f38;
};

struct Touch {
    u8 flags;
    u8 pad[0x29];
    u16 x;
    u16 y;
};

extern "C" {
extern G *data_0213e70c;
extern Touch *gStylus;
extern u8 data_02125f9c[];
s32 Stylus_FindRect(Touch *, Pt, void *, s32, s32 *);
void Sound_Play(s32);
void SocialGame_SetMode(St *, s32);
void CSocialScreen_UpdateButtonAnims(O *);
void Palette_SetAnimationTime(Spr *, Fx32, s32);
void CActorSprite_SetPaletteSlot(Spr *, s32);

static inline void Touched(O *o) {
    s32 mode;
    s32 k;
    s32 sel;
    Pt p;
    Touch *tp;
    Ent *e;

    mode = data_0213e70c->s->mode;
    if (mode == 2 || mode == 4) {
        tp = gStylus;
        if ((((u32) (tp->flags << 27)) >> 31) != 0) {
            p.x = tp->x;
            p.y = tp->y;
            if (Stylus_FindRect(tp, p, data_02125f9c, 3, &sel) != 0) {
                k     = sel;
                e     = &data_0213e70c->e[k];
                e->b3 = 1;
                e->b1 = 1;
                e->b0 = 0;
                o->spr[(u32) (k + 6)]->flags |= 1;
                if (k == data_0213e70c->s->fc4) {
                    Sound_Play(0x15e);
                } else {
                    Sound_Play(0x15d);
                }
                SocialGame_SetMode(data_0213e70c->s, 1);
            }
        }
    }
}

/* Social game screen: detects the touch of an action (sound 0x15E if right, 0x15D otherwise) and highlights the
 * expected action, or all three if level +0x11 is 1 or 2. */
void CSocialScreen_Update(O *self) {
    s32 mode;
    s32 i;
    s32 k;
    Touch *tp;
    G *screen;
    Ent *e;

    Touched(self);
    CSocialScreen_UpdateButtonAnims(self);
    screen = data_0213e70c;
    mode   = screen->s->mode;
    if (screen->f12 != mode) {
        if (mode == 4) {
            Palette_SetAnimationTime(self->f38, Fx32(0), 0);
            self->f38->f10 = Fx32(0x249);
            screen         = data_0213e70c;
            switch (screen->f11) {
                case 0:
                    CActorSprite_SetPaletteSlot(self->spr[(u32) (screen->s->fc4 + 3)], 4);
                    break;
                case 1:
                case 2:
                    for (i = 0; i < 3; i++) {
                        CActorSprite_SetPaletteSlot(self->spr[(u32) (i + 3)], 4);
                    }
                    break;
            }
        } else {
            self->f38->f10 = Fx32(0);
            for (i = 0; i < 3; i++) {
                CActorSprite_SetPaletteSlot(self->spr[(u32) (i + 3)], 2);
            }
        }
    }
    data_0213e70c->f12 = data_0213e70c->s->mode;
}
}

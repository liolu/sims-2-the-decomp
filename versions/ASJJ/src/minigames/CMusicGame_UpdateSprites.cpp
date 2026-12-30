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

struct Sprite {
    u8 pad0[0x54];
    Fx32 y; /* 0x54 */
};

struct SpriteSet {
    Sprite **list;
};

struct Creator {
    u8 pad0[8];
    s32 mode; /* 0x8 */
    u8 padc[0x18];
    SpriteSet *sprites; /* 0x24 */
    u8 pad28[0x8ba];
    u8 f8e2;
    u8 f8e3[3];
    u8 pad8e6;
    u8 f8e7;
    u8 pad8e8[2];
    u8 f8ea;
    u8 f8eb;
    u8 f8ec;
    u8 f8ed;
    u8 pad8ee[0x54];
    u8 f942;
    u8 pad943;
    u8 f944;
    u8 pad945[0xfb];
    u32 fa40;
    u32 fa44;
    u32 fa48;
    u8 pada4c[6];
    u8 fa52;
    u8 pada53[2];
    u8 fa55;
    u8 pada56;
    u8 fa57;
    u8 fa58;
    u8 pada59[7];
    u8 fa60[3];
};

extern "C" {
void CActorSprite_SetFrame(Sprite *, u8);
void CActorSprite_SetPaletteSlot(Sprite *, s32);
}

static inline Fx32 IntToFx(s32 x) {
    return Fx32(x << 12);
}

/* Updates the 42 mixer sprites: pressed or greyed buttons, active tracks, filter sliders, keyboard keys and the
 * three digit tempo. */
extern "C" void CMusicGame_UpdateSprites(Creator *self) {
    s32 i;
    u32 litMask;
    u32 greyedMask;
    s32 j;
    s32 tab;
    s32 sel;
    u8 n;

    greyedMask = 0;

    switch (self->mode) {
        case 0:
            if (self->fa55 == 1 || self->fa55 == 2 || self->fa55 == 10) {
                greyedMask = 0x7c;
            } else if (self->fa55 == 5) {
                greyedMask = ~0x40;
            }
            break;
        case 1:
            greyedMask = ~0x17;
            if (self->fa55 == 1 || self->fa55 == 2 || self->fa55 == 10) {
                greyedMask |= 0x3c;
            }
            break;
    }
    self->fa40 &= ~self->fa48;
    self->fa48 = 0;
    self->fa44 |= self->fa40;
    litMask = self->fa40;
    if (self->fa52 & 4) {
        litMask |= 0x80;
        litMask |= self->f942 << 12;
        if (self->f944 != 2) {
            litMask |= 0x100000 << self->f944;
        }
    }
    if (self->fa55 == 5) {
        litMask |= 0x40;
    }
    if (self->fa55 == 2) {
        litMask |= 3;
    }
    if (self->fa55 == 1) {
        litMask |= 1;
    }
    if (self->fa55 == 8 || self->fa55 == 9) {
        litMask |= 0x10;
    }
    litMask |= 1 << (self->f8ed + 0x14);
    sel = self->fa57;
    if (sel != 0x27 && self->fa58 == sel) {
        litMask |= 1 << sel;
        if (sel == 1) {
            litMask |= 1;
        }
    }
    tab = 0;
    switch (self->f8e7) {
        case 0:
            break;
        case 1:
            tab = 0;
            break;
        case 2:
            tab = 1;
            break;
        case 3:
            tab = 2;
            break;
        case 4:
            break;
        case 5:
            tab = 3;
            break;
    }
    litMask |= 1 << (tab + 0x16);
    litMask &= ~greyedMask;
    for (i = 0; i < 0x1a; i++) {
        if (i != 8 && i != 9) {
            if (litMask & (1 << i)) {
                CActorSprite_SetFrame(self->sprites->list[i], 1);
            } else {
                CActorSprite_SetFrame(self->sprites->list[i], 0);
            }
        }
        if (greyedMask & (1 << i)) {
            CActorSprite_SetPaletteSlot(self->sprites->list[i], 7);
        } else if (i >= 0xc && i <= 0x13 && !(self->f8e2 & (1 << (i - 0xc)))) {
            CActorSprite_SetPaletteSlot(self->sprites->list[i], 6);
        } else {
            CActorSprite_SetPaletteSlot(self->sprites->list[i], 5);
        }
    }
    for (j = 0x1a; j < 0x27; j++) {
        CActorSprite_SetFrame(self->sprites->list[j], 0);
    }
    for (j = 0; j < 3; j++) {
        n = self->fa60[j];
        if (n == 0xd) {
            n = self->f8e3[j];
        }
        if (n != 0xd) {
            CActorSprite_SetFrame(self->sprites->list[n + 0x1a], 1);
        }
    }
    self->sprites->list[8]->y = IntToFx((0x1a - self->f8ea) * 0x38 / 28 + 0x29);
    self->sprites->list[9]->y = IntToFx((0x1a - self->f8eb) * 0x38 / 28 + 0x29);
    CActorSprite_SetFrame(self->sprites->list[0x27], self->f8ec % 10 + 1);
    if (self->f8ec >= 10) {
        CActorSprite_SetFrame(self->sprites->list[0x28], self->f8ec / 10 % 10 + 1);
    } else {
        CActorSprite_SetFrame(self->sprites->list[0x28], 0);
    }
    if (self->f8ec >= 100) {
        CActorSprite_SetFrame(self->sprites->list[0x29], self->f8ec / 100 % 10 + 1);
    } else {
        CActorSprite_SetFrame(self->sprites->list[0x29], 0);
    }
}

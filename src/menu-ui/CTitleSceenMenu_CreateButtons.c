/* compiler: 1.2/sp2p3 -pragma "opt_common_subs off" */
#include "classes.h"
#include "m2c.h"

typedef struct {
    u16 v;
} U16One;
typedef struct {
    u16 a, b;
} U16Pair;
typedef struct {
    u8 a, b, c, d;
} U8Quad;

typedef struct {
    s32 A[6];
    s32 B[6];
    U16Pair hh;
    U8Quad bb;
} Fr;

extern s32 gScreen;
extern s32 data_027e0004;
extern u16 data_ov016_0214ab40;
extern u8 data_ov016_0214ab5c;
extern s16 data_ov016_0214ab64[];
extern s16 data_ov016_0214ab6c[];
extern u8 data_ov016_0214ab74;
extern u8 data_ov016_0214ab7c;

void Bg_ClearLayer(s32);
void Bg_SetControl(s32, U16One);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void Bg_SetPriority(s32, s32);
void Screen_SetBlendPlanes(s32, s32);
void Screen_SetBlendAlpha(s32, s32);
u8 *Mem_New(s32, s32, s32);
u8 *CActorSprite_CtorAlloc(u8 *, s32);
void CActorSprite_SetPaletteSlot(u8 *, s32);
void CActorSprite_SetResource(u8 *, u8 *);
void CActorSprite_SetPriority(u8 *, s32);

/* State 1 of the title screen: loads background 0x1EC1, prepares the fade and creates the 4 buttons, each in a
 * normal (+0x28) and a pressed (+0x38) version. */
void CTitleSceenMenu_CreateButtons(CTitleSceenMenu *self) {
    Fr fr;
    u8 *pb;
    u16 *pa;
    u8 *sprite;
    u8 *p;
    s32 x;
    s32 y;
    u8 i;

    if (self->timer != 0) {
        self->timer--;
        return;
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    Bg_ClearLayer(0);
    data_027e0004 |= 0x400000;
    Bg_SetControl(3, *(U16One *) &data_ov016_0214ab40);
    pb    = (u8 *) &fr.bb;
    pb[0] = 0;
    pb[1] = 0;
    pb[2] = 0;
    pb[3] = 0;
    pa    = (u16 *) &fr.hh;
    pa[0] = 0;
    pa[1] = 0;
    Bg_LoadFile(3, 0x1ec1, 1, 0, 0, 0x100, fr.hh, fr.bb, 0);
    Bg_SetPriority(1, 0);
    Bg_SetPriority(0, 1);
    Screen_SetBlendPlanes(2, 0x1d);
    Screen_SetBlendAlpha(0x10, 0);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    self->state++;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    for (i = 0; i < 4; i++) {
        sprite = Mem_New(0x74, 0, 4);
        if (sprite != 0) {
            sprite = CActorSprite_CtorAlloc(sprite, 0);
        }
        *(u8 **) ((u8 *) self + i * 4 + 0x28) = sprite;
        CActorSprite_SetPaletteSlot(*(u8 **) ((u8 *) self + i * 4 + 0x28), 1);
        CActorSprite_SetResource(*(u8 **) ((u8 *) self + i * 4 + 0x28), &data_ov016_0214ab7c);
        CActorSprite_SetPriority(*(u8 **) ((u8 *) self + i * 4 + 0x28), 2);
        x                                                       = data_ov016_0214ab64[i] << 12;
        fr.A[0]                                                 = x;
        fr.B[0]                                                 = x;
        *(s32 *) (*(u8 **) ((u8 *) self + i * 4 + 0x28) + 0x50) = x;
        y                                                       = data_ov016_0214ab6c[i] << 12;
        fr.A[1]                                                 = y;
        fr.B[1]                                                 = y;
        *(s32 *) (*(u8 **) ((u8 *) self + i * 4 + 0x28) + 0x54) = y;
        sprite                                                  = Mem_New(0x74, 0, 4);
        if (sprite != 0) {
            sprite = CActorSprite_CtorAlloc(sprite, 0);
        }
        *(u8 **) ((u8 *) self + i * 4 + 0x38) = sprite;
        CActorSprite_SetPaletteSlot(*(u8 **) ((u8 *) self + i * 4 + 0x38), 2);
        CActorSprite_SetResource(*(u8 **) ((u8 *) self + i * 4 + 0x38), &data_ov016_0214ab74);
        CActorSprite_SetPriority(*(u8 **) ((u8 *) self + i * 4 + 0x38), 2);
        p = *(u8 **) ((u8 *) self + i * 4 + 0x38);
        *(s32 *) (p + 4) &= ~1;
        x                                                       = data_ov016_0214ab64[i] << 12;
        fr.A[2]                                                 = x;
        fr.B[2]                                                 = x;
        *(s32 *) (*(u8 **) ((u8 *) self + i * 4 + 0x38) + 0x50) = x;
        y                                                       = data_ov016_0214ab6c[i] << 12;
        fr.A[3]                                                 = y;
        fr.B[3]                                                 = y;
        *(s32 *) (*(u8 **) ((u8 *) self + i * 4 + 0x38) + 0x54) = y;
    }
    sprite = Mem_New(0x74, 0, 4);
    if (sprite != 0) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->unk_48 = sprite;
    CActorSprite_SetPaletteSlot(self->unk_48, 3);
    CActorSprite_SetResource(self->unk_48, &data_ov016_0214ab5c);
    CActorSprite_SetPriority(self->unk_48, 2);
    x                              = 0x42000;
    fr.A[4]                        = x;
    fr.B[4]                        = x;
    *(s32 *) (self->unk_48 + 0x50) = x;
    y                              = 0x9c000;
    fr.A[5]                        = y;
    fr.B[5]                        = y;
    *(s32 *) (self->unk_48 + 0x54) = y;
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
}

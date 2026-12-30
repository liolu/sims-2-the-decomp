/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} W32;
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
    u8 pad0[4];
    u16 x4;
    u8 x6;
    u8 x7;
} Q;
typedef struct {
    s32 x;
    s32 y;
} Pos;
typedef struct {
    u8 pad0[0x24];
    u8 x24[0x4678 - 0x24];
    s32 x4670[3];
} Glob;

typedef struct {
    u32 lo : 10;
    u32 mode : 2;
    u32 pal : 4;
    u32 hi : 16;
} F14;

typedef struct {
    u8 pad0[0x18];
    u8 *x18[6];
    u8 *x30[2];
    u8 *x38;
    u8 *x3c;
    u8 pad40[0x70 - 0x40];
    s32 x70;
    s32 x74;
    s32 x78;
    u8 pad7c[0x9c - 0x7c];
    u8 *x9c[4];
    void *xac[4];
    char xbc[4][4];
    u8 xcc[4];
    U16One xd0;
    u16 pad;
    u8 *xd4[3];
    s32 xe0;
} Obj;

extern u8 GPMenu_CPocketButton_vtable[];
extern u8 GPMenu_CActionButton_vtable[];
extern u8 GPMenu_CCountableButton_vtable[];
extern u8 GPMenu_CToolButton_vtable[];
extern Q data_0211f44c;
extern Q gActionButtonImages[];
extern Pos data_0213dff8[];
extern Pos data_0213dfb0[];
extern Pos data_0213dfd8[];
extern Pos data_0213dfc0[];
extern Glob *gState;
extern char data_02131ebc[];

u8 *Mem_New(s32, s32, s32);
void IActorStylus_Ctor(u8 *, s32);
void Vec2_ZeroCtor(u8 *);
void CActorSprite_SetResource(u8 *, Q *);
void GPMenu_SetSpriteVisible(u8 *, s32);
u16 GPMenu_GetButtonIndex(u8 *);
void Vec2_Copy(void *, void *);
void Fx_FromInt(void *, s32);
void IActorStylus_SetRegionBox(u8 *, W32, W32, W32, W32);
s32 GPMenu_CActionButton_GetImageIndex(u8 *);
u8 *CActorSprite_CtorAlloc(u8 *, s32);
int sprintf(char *, const char *, ...);
void Text_SetFont(s32, s32, s32);
void *CActorSprite_CreateText(void *);
void CActorSprite_CenterTextAt(void *, s32, s32);
void GPMenu_CTabPockets_LoadItems(Obj *);
void Bg_SetControlHidden(s32, U16One);
void Bg_LoadFile(s32, s32, s32, s32, s32, s32, U16Pair, U8Quad, s32);
void Bg_HideLayer(s32);
s32 GPMenu_IsToolOwned(s32);
void CActorSprite_SetFrame(u8 *, s32);
s32 Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, s32, s32);

/* Opens the Pockets tab: creates 6 item cells, 2 action buttons, 4 counters (State+0x24, small font from 250) and
 * 3 tools. */
void GPMenu_CTabPockets_Open(Obj *self) {
    u8 locals[0x6C];
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    u8 *sprite;
    s32 coord;
    u8 *rectBytes;
    u16 *posWords;

    for (i = 0; i < 6; i++) {
        sprite = Mem_New(0x9c, 0, 4);
        if (sprite != NULL) {
            IActorStylus_Ctor(sprite, (u16) i);
            *(u8 **) sprite           = GPMenu_CPocketButton_vtable;
            *(Obj **) (sprite + 0x90) = self;
            Vec2_ZeroCtor(sprite + 0x94);
            *(s32 *) (sprite + 0x14) = (*(s32 *) (sprite + 0x14) & ~0xF000) | ((((u16) i + 6) & 0xF) << 12);
            *(s32 *) (sprite + 0x14) = (*(s32 *) (sprite + 0x14) & ~0xC00) | 0x800;
            *(s32 *) (sprite + 0x10) &= ~0xC00;
            *(s32 *) (sprite + 0x10) &= ~0x2000;
            CActorSprite_SetResource(sprite, &data_0211f44c);
            GPMenu_SetSpriteVisible(sprite, 0);
            Vec2_Copy(sprite + 0x50, &data_0213dff8[GPMenu_GetButtonIndex(sprite)]);
            Fx_FromInt(locals + 0x78 - 0x48, 0x10);
            Fx_FromInt(locals + 0x74 - 0x48, 0x10);
            Fx_FromInt(locals + 0x70 - 0x48, -0x10);
            Fx_FromInt(locals + 0x6C - 0x48, -0x10);
            IActorStylus_SetRegionBox(sprite, *(W32 *) (locals + 0x6C - 0x48), *(W32 *) (locals + 0x70 - 0x48),
                                      *(W32 *) (locals + 0x74 - 0x48), *(W32 *) (locals + 0x78 - 0x48));
        }
        self->x18[i] = sprite;
    }

    sprite = Mem_New(0x98, 0, 4);
    if (sprite != NULL) {
        IActorStylus_Ctor(sprite, 0);
        *(u8 **) sprite           = GPMenu_CActionButton_vtable;
        *(Obj **) (sprite + 0x90) = self;
        *(s32 *) (sprite + 0x14)  = (*(s32 *) (sprite + 0x14) & ~0xF000) | 0x1000;
        *(s32 *) (sprite + 0x14)  = (*(s32 *) (sprite + 0x14) & ~0xC00) | 0xC00;
        *(s32 *) (sprite + 0x10) &= ~0xC00;
        *(s32 *) (sprite + 0x10) &= ~0x2000;
        CActorSprite_SetResource(sprite, &gActionButtonImages[GPMenu_CActionButton_GetImageIndex(sprite)]);
        GPMenu_SetSpriteVisible(sprite, 1);
        Vec2_Copy(sprite + 0x50, &data_0213dfb0[GPMenu_GetButtonIndex(sprite)]);
        Fx_FromInt(locals + 0x88 - 0x48, 0x10);
        Fx_FromInt(locals + 0x84 - 0x48, 0x10);
        Fx_FromInt(locals + 0x80 - 0x48, -0x10);
        Fx_FromInt(locals + 0x7C - 0x48, -0x10);
        IActorStylus_SetRegionBox(sprite, *(W32 *) (locals + 0x7C - 0x48), *(W32 *) (locals + 0x80 - 0x48),
                                  *(W32 *) (locals + 0x84 - 0x48), *(W32 *) (locals + 0x88 - 0x48));
        sprite[0x94] = 0;
    }
    self->x38 = sprite;

    sprite = Mem_New(0x98, 0, 4);
    if (sprite != NULL) {
        IActorStylus_Ctor(sprite, 1);
        *(u8 **) sprite           = GPMenu_CActionButton_vtable;
        *(Obj **) (sprite + 0x90) = self;
        *(s32 *) (sprite + 0x14)  = (*(s32 *) (sprite + 0x14) & ~0xF000) | 0x1000;
        *(s32 *) (sprite + 0x14)  = (*(s32 *) (sprite + 0x14) & ~0xC00) | 0xC00;
        *(s32 *) (sprite + 0x10) &= ~0xC00;
        *(s32 *) (sprite + 0x10) &= ~0x2000;
        CActorSprite_SetResource(sprite, &gActionButtonImages[GPMenu_CActionButton_GetImageIndex(sprite)]);
        GPMenu_SetSpriteVisible(sprite, 1);
        Vec2_Copy(sprite + 0x50, &data_0213dfb0[GPMenu_GetButtonIndex(sprite)]);
        Fx_FromInt(locals + 0x98 - 0x48, 0x10);
        Fx_FromInt(locals + 0x94 - 0x48, 0x10);
        Fx_FromInt(locals + 0x90 - 0x48, -0x10);
        Fx_FromInt(locals + 0x8C - 0x48, -0x10);
        IActorStylus_SetRegionBox(sprite, *(W32 *) (locals + 0x8C - 0x48), *(W32 *) (locals + 0x90 - 0x48),
                                  *(W32 *) (locals + 0x94 - 0x48), *(W32 *) (locals + 0x98 - 0x48));
        sprite[0x94] = 0;
    }
    self->x3c = sprite;

    for (j = 0; j <= 1; j++) {
        sprite = Mem_New(0x74, 0, 4);
        if (sprite != NULL) {
            sprite = CActorSprite_CtorAlloc(sprite, 0);
        }
        self->x30[j]                          = sprite;
        ((F14 *) (self->x30[j] + 0x14))->pal  = 5;
        ((F14 *) (self->x30[j] + 0x14))->mode = 1;
        *(s32 *) (self->x30[j] + 0x10) &= ~0xC00;
        *(s32 *) (self->x30[j] + 0x10) &= ~0x2000;
        *(s32 *) (self->x30[j] + 0x4) &= ~1;
        CActorSprite_SetResource(self->x30[j], &gActionButtonImages[j]);
    }

    *(s32 *) (locals + 0x4C - 0x48) = 0xAA000;
    coord                           = *(s32 *) (locals + 0x4C - 0x48);
    *(s32 *) (locals + 0x50 - 0x48) = coord;
    *(s32 *) (self->x30[1] + 0x54)  = coord;

    for (k = 0; k < 4; k++) {
        u8 *counter;
        counter = Mem_New(0x94, 0, 4);
        if (counter != NULL) {
            IActorStylus_Ctor(counter, (u16) k);
            *(u8 **) counter           = GPMenu_CCountableButton_vtable;
            *(Obj **) (counter + 0x90) = self;
            *(s32 *) (counter + 0x4) &= ~1;
            coord                           = data_0213dfd8[(u16) k].x;
            *(s32 *) (locals + 0x64 - 0x48) = coord;
            *(s32 *) (counter + 0x50)       = coord;
            coord                           = data_0213dfd8[(u16) k].y;
            *(s32 *) (locals + 0x68 - 0x48) = coord;
            *(s32 *) (counter + 0x54)       = coord;
            *(s32 *) (locals + 0x60 - 0x48) = 0x16000;
            *(s32 *) (locals + 0x5C - 0x48) = 0xC000;
            *(s32 *) (locals + 0x58 - 0x48) = -0xC000;
            *(s32 *) (locals + 0x54 - 0x48) = -0xC000;
            IActorStylus_SetRegionBox(counter, *(W32 *) (locals + 0x54 - 0x48), *(W32 *) (locals + 0x58 - 0x48),
                                      *(W32 *) (locals + 0x5C - 0x48), *(W32 *) (locals + 0x60 - 0x48));
        }
        self->x9c[k]                      = counter;
        *(char **) (locals + 0x48 - 0x48) = self->xbc[k];
        self->xcc[k]                      = gState->x24[k];
        sprintf(self->xbc[k], data_02131ebc, self->xcc[k]);
        if (gState->x24[k] >= 0xFA) {
            Text_SetFont(0, 9, 0);
        } else {
            Text_SetFont(0, 0, 0);
        }
        self->xac[k] = CActorSprite_CreateText(locals + 0x48 - 0x48);
        CActorSprite_CenterTextAt(self->xac[k], (s16) (data_0213dfd8[k].x >> 12), 0xB2);
        *(s32 *) ((u8 *) self->xac[k] + 0x14) = (*(s32 *) ((u8 *) self->xac[k] + 0x14) & ~0xC00) | 0x400;
    }

    Text_SetFont(3, 0, 0);
    self->x70 = 0;
    self->x74 = -1;
    GPMenu_CTabPockets_LoadItems(self);
    Bg_SetControlHidden(3, self->xd0);
    rectBytes    = locals + 0xB0 - 0x48;
    rectBytes[0] = 0;
    rectBytes[1] = 0;
    rectBytes[2] = 0;
    rectBytes[3] = 0;
    posWords     = (u16 *) (locals + 0xAC - 0x48);
    posWords[0]  = 0;
    posWords[1]  = 0;
    Bg_LoadFile(3, 0x1A60, 0, 0x10, 0x10, 0xF0, *(U16Pair *) (locals + 0xAC - 0x48), *(U8Quad *) (locals + 0xB0 - 0x48), 0);
    Bg_HideLayer(3);

    for (m = 0; m < 3; m++) {
        sprite = Mem_New(0x9c, 0, 4);
        if (sprite != NULL) {
            IActorStylus_Ctor(sprite, (u16) m);
            *(u8 **) sprite           = GPMenu_CToolButton_vtable;
            *(Obj **) (sprite + 0x90) = self;
            Vec2_ZeroCtor(sprite + 0x94);
            *(s32 *) (sprite + 0x14) = (*(s32 *) (sprite + 0x14) & ~0xF000) | ((((u16) m + 0xD) & 0xF) << 12);
            *(s32 *) (sprite + 0x14) = (*(s32 *) (sprite + 0x14) & ~0xC00) | 0x800;
            *(s32 *) (sprite + 0x10) &= ~0xC00;
            *(s32 *) (sprite + 0x10) &= ~0x2000;
            CActorSprite_SetResource(sprite, &gActionButtonImages[(u16) m + 7]);
            GPMenu_SetSpriteVisible(sprite, 1);
            CActorSprite_SetFrame(sprite, GPMenu_IsToolOwned(gState->x4670[(u16) m]));
            Vec2_Copy(sprite + 0x50, &data_0213dfc0[(u32) (u16) m]);
            Fx_FromInt(locals + 0xA8 - 0x48, 0x10);
            Fx_FromInt(locals + 0xA4 - 0x48, 0xC);
            Fx_FromInt(locals + 0xA0 - 0x48, -0x10);
            Fx_FromInt(locals + 0x9C - 0x48, -0xC);
            IActorStylus_SetRegionBox(sprite, *(W32 *) (locals + 0x9C - 0x48), *(W32 *) (locals + 0xA0 - 0x48),
                                      *(W32 *) (locals + 0xA4 - 0x48), *(W32 *) (locals + 0xA8 - 0x48));
        }
        self->xd4[m] = sprite;
    }
    self->xe0 = -1;
    Text_SetFont(3, 0, 0);
    self->x78 = Text_DrawLine(1, 0x80, 0xB, Text_GetString(0x72C), 1);
    Text_SetFont(0, 0, -1);
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    s32 v;
} W32;

typedef struct {
    s32 x, y;
} Pos;

typedef struct {
    u8 pad0[0x14];
    u32 x14;
    u16 x18;
    u16 pad1a;
    u8 pad1c[0x2c - 0x1c];
} Ent;

typedef struct {
    u8 pad0[0x21dc];
    Ent ents[24];
} Game;

typedef struct {
    u8 pad0[0xc];
    u8 *xc;
    u8 pad10[0x18 - 0x10];
    s32 x18;
    s32 n;
    s32 x20;
    s32 x24;
    u8 pad28[4];
    Ent *list[24];
    u8 *spr[4];
    u8 *x9c;
    u8 *xa0;
    u8 *xa4;
    u8 *xa8;
    u8 *xac;
    s32 xb0;
} Obj;

struct VObj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(u8);
};

extern "C" {
extern Game *gState;
extern u8 GPMenu_CNPCButton_vtable[];
extern Pos data_0213e520[];
extern u8 GPMenu_CButtonArrow_vtable[];
extern Pos data_0213e510[];
extern u8 data_0211f954[];
extern u8 data_0211f95c[];
extern u8 data_0211f964[];
extern u8 CActorStylusPushbutton_vtable[];
extern u8 data_0211f96c[];
extern s32 gScreen;
extern u8 data_02132530[];

void Text_SetFont(s32, s32, s32);
s32 Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, s32, s32);
u8 *Mem_New(s32, s32, s32);
void IActorStylus_Ctor(u8 *, u16);
void IActorStylus_SetRegionBox(u8 *, W32, W32, W32, W32);
void *ObjectDef_GetNpc(u16);
void CActorSprite_SetResource(u8 *, void *);
u8 *CActorSprite_CtorAlloc(u8 *, s32);
s32 RomBin_Load(s32);
u8 *Mem_NewDefault(s32);
u8 *Palette_StartAnimation(u8 *, void *, s32, void *, W32);
void GPMenu_CTabRelations_ShowNpc(Obj *);

/* Opens the Relations tab: lists the characters met (bit 0 of +0x14 in State+0x21DC, 24 at most) and creates
 * portraits, arrows and the secret button. */
void GPMenu_CTabRelations_Open(Obj *self) {
    u8 locals[0x68];
    s32 i;
    Ent *npc;
    s32 j;
    u8 *sprite;
    s32 m;
    s32 slot;
    u8 *portraitSprite;
    s32 *spritePos;
    s32 coord;
    Pos *positions;
    u8 *core;

    Text_SetFont(3, 0, 0);
    self->x18 = Text_DrawLine(1, 0x90, 0xb, Text_GetString(0x72e), 1);
    self->x18 = Text_DrawLine(self->x18, 0xcc, 0x35, Text_GetString(0xb5), 1);
    self->x18 = Text_DrawLine(self->x18, 0xcc, 0x5c, Text_GetString(0xb6), 1);
    self->n   = 0;
    for (i = 0; i < 24; i++) {
        npc = &gState->ents[i];
        if (npc->x14 & 1) {
            self->list[self->n++] = npc;
        }
    }
    self->x20 = 0;
    for (j = 0; j < 4; j++) {
        sprite = Mem_New(0x94, 0, 4);
        if (sprite != NULL) {
            IActorStylus_Ctor(sprite, (u16) j);
            *(u8 **) sprite           = GPMenu_CNPCButton_vtable;
            *(Obj **) (sprite + 0x90) = self;
            *(u32 *) (sprite + 0x14)  = (*(u32 *) (sprite + 0x14) & ~0xf000) | ((((u16) j + 8) & 0xf) << 12);
            *(u32 *) (sprite + 0x14)  = (*(u32 *) (sprite + 0x14) & ~0xc00) | 0x800;
            *(s32 *) (locals + 0x28)  = 0x10000;
            *(s32 *) (locals + 0x24)  = 0x10000;
            *(s32 *) (locals + 0x20)  = -0x10000;
            *(s32 *) (locals + 0x1c)  = -0x10000;
            IActorStylus_SetRegionBox(sprite, *(W32 *) (locals + 0x1c), *(W32 *) (locals + 0x20), *(W32 *) (locals + 0x24),
                                      *(W32 *) (locals + 0x28));
        }
        self->spr[j] = sprite;
        if (j < self->n) {
            CActorSprite_SetResource(self->spr[j & 3], ObjectDef_GetNpc(self->list[j]->x18));
        } else {
            *(u32 *) (self->spr[j] + 4) &= ~1;
        }
    }
    self->x24 = -(self->n == 0);
    positions = data_0213e520;
    for (m = 0; m < 4; m++) {
        slot                     = (m - self->x20) & 3;
        portraitSprite           = self->spr[m];
        spritePos                = (s32 *) (portraitSprite + 0x50);
        coord                    = positions[slot].x;
        *(s32 *) (locals + 0x50) = coord;
        spritePos[0]             = coord;
        coord                    = positions[slot].y;
        *(s32 *) (locals + 0x54) = coord;
        spritePos[1]             = coord;
    }

    sprite = Mem_New(0x98, 0, 4);
    if (sprite != NULL) {
        IActorStylus_Ctor(sprite, 0);
        *(u8 **) sprite           = GPMenu_CButtonArrow_vtable;
        *(Obj **) (sprite + 0x90) = self;
        *(u32 *) (sprite + 0x14)  = (*(u32 *) (sprite + 0x14) & ~0xf000) | 0x5000;
        *(u32 *) (sprite + 0x14)  = (*(u32 *) (sprite + 0x14) & ~0xc00) | 0x800;
        coord                     = data_0213e510[0].x;
        *(s32 *) (locals + 0x58)  = coord;
        *(s32 *) (sprite + 0x50)  = coord;
        coord                     = data_0213e510[0].y;
        *(s32 *) (locals + 0x5c)  = coord;
        *(s32 *) (sprite + 0x54)  = coord;
        CActorSprite_SetResource(sprite, data_0211f954);
        *(s32 *) (locals + 0x38) = 0x8000;
        *(s32 *) (locals + 0x34) = 0x10000;
        *(s32 *) (locals + 0x30) = -0x8000;
        *(s32 *) (locals + 0x2c) = -0x10000;
        IActorStylus_SetRegionBox(sprite, *(W32 *) (locals + 0x2c), *(W32 *) (locals + 0x30), *(W32 *) (locals + 0x34),
                                  *(W32 *) (locals + 0x38));
    }
    self->x9c = sprite;
    sprite    = Mem_New(0x98, 0, 4);
    if (sprite != NULL) {
        IActorStylus_Ctor(sprite, 1);
        *(u8 **) sprite           = GPMenu_CButtonArrow_vtable;
        *(Obj **) (sprite + 0x90) = self;
        *(u32 *) (sprite + 0x14)  = (*(u32 *) (sprite + 0x14) & ~0xf000) | 0x5000;
        *(u32 *) (sprite + 0x14)  = (*(u32 *) (sprite + 0x14) & ~0xc00) | 0x800;
        coord                     = data_0213e510[1].x;
        *(s32 *) (locals + 0x60)  = coord;
        *(s32 *) (sprite + 0x50)  = coord;
        coord                     = data_0213e510[1].y;
        *(s32 *) (locals + 0x64)  = coord;
        *(s32 *) (sprite + 0x54)  = coord;
        CActorSprite_SetResource(sprite, data_0211f95c);
        *(s32 *) (locals + 0x48) = 0x8000;
        *(s32 *) (locals + 0x44) = 0x10000;
        *(s32 *) (locals + 0x40) = -0x8000;
        *(s32 *) (locals + 0x3c) = -0x10000;
        IActorStylus_SetRegionBox(sprite, *(W32 *) (locals + 0x3c), *(W32 *) (locals + 0x40), *(W32 *) (locals + 0x44),
                                  *(W32 *) (locals + 0x48));
    }
    self->xa0 = sprite;
    *(u32 *) (self->x9c + 4) &= ~1;
    *(u32 *) (self->xa0 + 4) &= ~1;

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->xa4                   = sprite;
    *(u32 *) (self->xa4 + 0x14) = (*(u32 *) (self->xa4 + 0x14) & ~0xf000) | 0x6000;
    *(u32 *) (self->xa4 + 0x14) = (*(u32 *) (self->xa4 + 0x14) & ~0xc00) | 0x400;
    CActorSprite_SetResource(self->xa4, data_0211f964);
    *(u32 *) (self->xa4 + 4) &= ~1;

    sprite = Mem_New(0xa0, 0, 4);
    if (sprite != NULL) {
        IActorStylus_Ctor(sprite, 0);
        *(u8 **) sprite          = CActorStylusPushbutton_vtable;
        *(u8 **) (sprite + 0x90) = data_0211f96c;
        *(s32 *) (sprite + 0x94) = 1;
        *(s32 *) (sprite + 0x98) = 0;
        sprite[0x9c]             = 1;
        sprite[0x9d]             = 0;
        ((VObj *) sprite)->f9(sprite[0x9d]);
    }
    self->xa8               = sprite;
    *(s32 *) (locals + 0xc) = 0x13000;
    *(s32 *) (locals + 0x8) = 0x34000;
    *(s32 *) (locals + 0x4) = 0;
    *(s32 *) (locals + 0x0) = 0;
    IActorStylus_SetRegionBox(self->xa8, *(W32 *) (locals + 0x0), *(W32 *) (locals + 0x4), *(W32 *) (locals + 0x8),
                              *(W32 *) (locals + 0xc));
    *(s32 *) (locals + 0x10) = 0x9f000;
    *(s32 *) (locals + 0x14) = 0x1b000;
    spritePos                = (s32 *) (self->xa8 + 0x50);
    spritePos[0]             = *(s32 *) (locals + 0x10);
    coord                    = *(s32 *) (locals + 0x14);
    *(s32 *) (locals + 0x4c) = coord;
    spritePos[1]             = coord;
    *(u32 *) (self->xa8 + 4) &= ~1;
    *(u32 *) (self->xa8 + 0x14) = (*(u32 *) (self->xa8 + 0x14) & ~0xc00) | 0x400;
    core                        = self->xc;
    *(s32 *) (core + 0xd4)      = 0x50;
    *(s32 *) (core + 0xd8)      = 0x20;
    *(s32 *) (core + 0xdc)      = 0x53;
    *(s32 *) (core + 0xe0)      = 0x23;
    self->xb0                   = RomBin_Load(0x1c1b);
    sprite                      = Mem_NewDefault(0x18);
    if (sprite != NULL) {
        *(s32 *) (locals + 0x18) = 0x100;
        sprite = Palette_StartAnimation(sprite, (u16 *) ((gScreen << 10) + 0x5000200) + 0x70, self->xb0, data_02132530,
                                        *(W32 *) (locals + 0x18));
    }
    self->xac = sprite;
    GPMenu_CTabRelations_ShowNpc(self);
}
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    s32 v;
} W32;

typedef struct {
    u16 priority : 2;
    u16 charBase : 3;
    u16 unk5 : 2;
    u16 colorMode : 1;
    u16 screenBase : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

typedef struct {
    u8 pad0[0xc];
    u8 *xc;
    u8 pad10[0x4e8 - 0x10];
    void *x4e8;
    u8 pad4ec[0x4f4 - 0x4ec];
    u8 *x4f4;
    u8 *x4f8;
    u8 *x4fc;
    u8 *x500;
    BgCnt x504;
    u16 pad506;
    s32 x508;
    u8 pad50c[0x514 - 0x50c];
    s32 x514;
    s32 x518;
    s32 x51c;
    s32 x520;
    s32 x524;
    s32 x528;
    s32 x52c;
    s32 x530;
    u8 pad534[0x634 - 0x534];
    u8 x634;
} Obj;

extern BgCnt data_0211f940;
extern u8 GPMenu_CArrowButton_vtable[];
extern u8 GPMenu_CListButton_vtable[];
extern s32 data_0213e500[];
extern u8 data_0211f944[];
extern u8 data_0211f94c[];

s32 Text_GetString(s32);
void Text_SetFont(s32, s32, s32);
void *CActorSprite_CreateText(void *);
void CActorSprite_CenterTextAt(void *, s32, s32);
void GPMenu_CTabGoals_CreateHotelScore(Obj *);
void Bg_SetControl(s32, BgCnt);
void Bg_FillTile(s32, s32, s32);
void Text_SetLayer(BgCnt);
void Bg_ClearLayerWithTile(s32, s32);
void Bg_SetScrollX(s32, s32);
s32 RomBin_GetUnpacked(s32);
void Bg_CopyTiles(s32, u16, u16, s32);
s32 RomBin_Load(s32);
u16 Bg_GetControl(s32);
void Bg_SetPriority(s32, s32);
u8 *Mem_New(s32, s32, s32);
u8 *CActorSprite_CtorAlloc(u8 *, s32);
void IActorStylus_Ctor(u8 *, s32);
void CActorSprite_SetResource(u8 *, void *);
void IActorStylus_SetRegionBox(u8 *, W32, W32, W32, W32);
void Fx_FromInt(void *, s32);
void Vec2_SetFromFx(void *, void *, void *);
void Vec2_Copy(void *, void *);
void GPMenu_SetSpriteVisible(u8 *, s32);

/* Opens the Goals tab: title 0x72D, hotel score, backgrounds 0xE4C and 0xE4D, icon, two arrows and the touch area
 * of the list. */
void GPMenu_CTabGoals_Open(Obj *self) {
    u8 locals[0x74];
    u8 *sprite;
    s32 coord;
    s32 *iconPos;

    *(s32 *) (locals + 0x8 - 4) = Text_GetString(0x72D);
    Text_SetFont(3, 0, 0);
    self->x4e8 = CActorSprite_CreateText(locals + 0x8 - 4);
    CActorSprite_CenterTextAt(self->x4e8, 0x80, 0xB);
    GPMenu_CTabGoals_CreateHotelScore(self);
    self->x504            = data_0211f940;
    self->x504.screenBase = (u16) * (s32 *) (self->xc + 0x78);
    self->x504.charBase   = (u16) * (s32 *) (self->xc + 0x7C);
    Bg_SetControl(3, self->x504);
    Bg_FillTile(3, 0, 0);
    Text_SetLayer(self->x504);
    Bg_ClearLayerWithTile(3, 0);
    self->x51c = 1;
    Bg_SetScrollX(3, -0x560000);
    Bg_SetScrollX(1, -0x560000);
    self->x524 = self->x51c;
    Bg_CopyTiles(3, self->x51c, 1, RomBin_GetUnpacked(0xE4C));
    self->x51c++;
    self->x508 = RomBin_Load(0xE4D);
    Bg_FillTile(1, 1, 10);
    *(u16 *) (locals + 0x4 - 4)   = Bg_GetControl(1);
    *(BgCnt *) (locals + 0x6 - 4) = *(BgCnt *) (locals + 0x4 - 4);
    self->x528                    = ((BgCnt *) (locals + 0x6 - 4))->priority;
    Bg_SetPriority(1, 2);

    sprite = Mem_New(0x74, 0, 4);
    if (sprite != NULL) {
        sprite = CActorSprite_CtorAlloc(sprite, 0);
    }
    self->x4f4                   = sprite;
    *(s32 *) (locals + 0xC - 4)  = 0x3D000;
    *(s32 *) (locals + 0x10 - 4) = 0x66000;
    iconPos                      = (s32 *) (self->x4f4 + 0x50);
    iconPos[0]                   = *(s32 *) (locals + 0xC - 4);
    coord                        = *(s32 *) (locals + 0x10 - 4);
    *(s32 *) (locals + 0x44 - 4) = coord;
    iconPos[1]                   = coord;
    *(s32 *) (self->x4f4 + 4) &= ~1;
    *(s32 *) (self->x4f4 + 0x14) = (*(s32 *) (self->x4f4 + 0x14) & ~0xF000) | 0x5000;
    *(s32 *) (self->x4f4 + 0x14) = (*(s32 *) (self->x4f4 + 0x14) & ~0xC00) | 0x800;

    sprite = Mem_New(0x98, 0, 4);
    if (sprite != NULL) {
        IActorStylus_Ctor(sprite, 0);
        *(u8 **) sprite              = GPMenu_CArrowButton_vtable;
        *(Obj **) (sprite + 0x90)    = self;
        *(s32 *) (sprite + 0x14)     = (*(s32 *) (sprite + 0x14) & ~0xF000) | 0x6000;
        *(s32 *) (sprite + 0x14)     = (*(s32 *) (sprite + 0x14) & ~0xC00) | 0x400;
        coord                        = data_0213e500[0];
        *(s32 *) (locals + 0x48 - 4) = coord;
        *(s32 *) (sprite + 0x50)     = coord;
        coord                        = data_0213e500[1];
        *(s32 *) (locals + 0x4C - 4) = coord;
        *(s32 *) (sprite + 0x54)     = coord;
        CActorSprite_SetResource(sprite, data_0211f944);
        *(s32 *) (locals + 0x20 - 4) = -0x8000;
        *(s32 *) (locals + 0x24 - 4) = 0x10000;
        *(s32 *) (locals + 0x28 - 4) = 0x8000;
        *(s32 *) (locals + 0x1C - 4) = -0x10000;
        IActorStylus_SetRegionBox(sprite, *(W32 *) (locals + 0x1C - 4), *(W32 *) (locals + 0x20 - 4),
                                  *(W32 *) (locals + 0x24 - 4), *(W32 *) (locals + 0x28 - 4));
    }
    self->x4f8 = sprite;

    sprite = Mem_New(0x98, 0, 4);
    if (sprite != NULL) {
        IActorStylus_Ctor(sprite, 1);
        *(u8 **) sprite              = GPMenu_CArrowButton_vtable;
        *(Obj **) (sprite + 0x90)    = self;
        *(s32 *) (sprite + 0x14)     = (*(s32 *) (sprite + 0x14) & ~0xF000) | 0x6000;
        *(s32 *) (sprite + 0x14)     = (*(s32 *) (sprite + 0x14) & ~0xC00) | 0x400;
        coord                        = data_0213e500[2];
        *(s32 *) (locals + 0x50 - 4) = coord;
        *(s32 *) (sprite + 0x50)     = coord;
        coord                        = data_0213e500[3];
        *(s32 *) (locals + 0x54 - 4) = coord;
        *(s32 *) (sprite + 0x54)     = coord;
        CActorSprite_SetResource(sprite, data_0211f94c);
        *(s32 *) (locals + 0x30 - 4) = -0x8000;
        *(s32 *) (locals + 0x34 - 4) = 0x10000;
        *(s32 *) (locals + 0x38 - 4) = 0x8000;
        *(s32 *) (locals + 0x2C - 4) = -0x10000;
        IActorStylus_SetRegionBox(sprite, *(W32 *) (locals + 0x2C - 4), *(W32 *) (locals + 0x30 - 4),
                                  *(W32 *) (locals + 0x34 - 4), *(W32 *) (locals + 0x38 - 4));
    }
    self->x4fc = sprite;
    *(s32 *) (self->x4f8 + 4) &= ~1;
    *(s32 *) (self->x4fc + 4) &= ~1;

    sprite = Mem_New(0x94, 0, 4);
    if (sprite != NULL) {
        IActorStylus_Ctor(sprite, 0);
        *(u8 **) sprite           = GPMenu_CListButton_vtable;
        *(Obj **) (sprite + 0x90) = self;
        Fx_FromInt(locals + 0x64 - 4, 0x35);
        Fx_FromInt(locals + 0x60 - 4, 0x56);
        Vec2_SetFromFx(locals + 0x58 - 4, locals + 0x60 - 4, locals + 0x64 - 4);
        Vec2_Copy(sprite + 0x50, locals + 0x58 - 4);
        GPMenu_SetSpriteVisible(sprite, 0);
        Fx_FromInt(locals + 0x74 - 4, 0x70);
        Fx_FromInt(locals + 0x70 - 4, 0xA0);
        Fx_FromInt(locals + 0x6C - 4, 0);
        Fx_FromInt(locals + 0x68 - 4, 0);
        IActorStylus_SetRegionBox(sprite, *(W32 *) (locals + 0x68 - 4), *(W32 *) (locals + 0x6C - 4),
                                  *(W32 *) (locals + 0x70 - 4), *(W32 *) (locals + 0x74 - 4));
    }
    self->x500 = sprite;

    *(volatile u16 *) REG_WININ_SUB  = 0x3F;
    *(volatile u16 *) REG_WINOUT_SUB = 0x35;
    *(volatile u16 *) REG_WIN0H_SUB  = 0x56F6;
    *(volatile u16 *) REG_WIN0V_SUB  = 0x34A5;
    *(volatile u32 *) REG_DISPCNT_SUB |= 0x2000;
    self->x518                   = 0;
    self->x514                   = 0;
    *(s32 *) (locals + 0x14 - 4) = 0;
    *(s32 *) (locals + 0x3C - 4) = 0;
    self->x52c                   = 0;
    *(s32 *) (locals + 0x18 - 4) = 0;
    *(s32 *) (locals + 0x40 - 4) = 0;
    self->x530                   = 0;
    self->x634                   = 1;
}

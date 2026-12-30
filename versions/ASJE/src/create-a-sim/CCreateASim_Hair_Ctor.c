/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[8];
} T16;
typedef struct Ctl {
    u32 w[0x16];
} Ctl;
typedef struct Arr {
    Ctl *c[12];
} Arr;
typedef struct Info {
    u8 pad[0x24];
    struct {
        u8 a, b;
    } bt[0x28];
    u16 f74;
    u16 f76;
} Info;
typedef struct Obj {
    u32 vt;
    Info *info;
    Arr *arr;
    u8 pad[0x24];
    u32 f30;
    u32 f34;
    u16 f38;
    u16 f3a;
    u16 f3c;
    u16 f3e;
    u16 f40;
    u16 f42;
    u16 f44;
    u16 f46;
    u8 f48;
    u8 f49;
} Obj;

void SpriteGroup_Ctor(u8 *a, s32 b);
void Mem_Set(u8 *a, s32 b, s32 c);
s32 CActorHero_GetPartVariant(s32 a, s32 b);
s32 CActorHero_GetHairColor(s32 a);
void SpriteGroup_AddFromTable(u8 *a, void *b, s32 c);
void CCreateASim_Hair_CreateIcons(u8 *a);
void CCreateASim_SetHairColor(void *a, s32 b);
void CCreateASim_Hair_UpdateSelection(u8 *a, s32 b, s32 c);
extern u8 CCreateASimMenu_vtable;
extern u8 CCreateASim_Hair_vtable;
extern u8 data_ov003_0214f928;
extern u8 data_ov003_0214f89c;
extern u8 data_ov003_0214f9e8;
extern u8 data_ov003_0214f8f0;
extern u8 data_ov003_0214f880;
extern u8 data_ov003_0214f998;
extern u8 data_ov003_0214f960;
extern u8 data_ov003_021509a4;
extern u8 data_ov003_0214faa4;

/* Constructor of the hair page: restores the previous choice, remembers hairstyle and color for cancelling (+0x44,
 * +0x46) and creates the icons. */
Obj *CCreateASim_Hair_Ctor(Obj *self, Info *menu) {
    volatile s32 fr[12];
    T16 colorZones;
    s32 hairColor;
    s32 posX;
    s32 posY;
    void *spriteTable;

    self->vt   = (u32) &CCreateASimMenu_vtable;
    self->info = menu;
    SpriteGroup_Ctor((u8 *) self + 8, 0x20);
    self->vt  = (u32) &CCreateASim_Hair_vtable;
    self->f3c = 0;
    self->f3a = 0;
    self->f3e = self->info->bt[self->info->f76].a;
    self->f38 = self->info->bt[self->info->f76].b;
    self->f3a = self->f3e;
    if (self->f3a > 1) {
        self->f3a = self->f3a + 7;
    }
    self->f3a = self->f3a + self->f38;
    self->f40 = 0;
    self->f42 = 0;
    self->f48 = 0;
    self->f49 = 0x1e;
    Mem_Set((u8 *) self + 0x10, 0, 0x20);
    self->f44 = CActorHero_GetPartVariant(((s32 *) ((u8 *) self->info + 0x48))[self->info->f76], 0);
    self->f46 = CActorHero_GetHairColor(((s32 *) ((u8 *) self->info + 0x48))[self->info->f76]);
    SpriteGroup_AddFromTable((u8 *) self + 8, &data_ov003_0214f928, 4);
    self->arr->c[2]->w[4] |= 0x10000000;
    self->arr->c[2]->w[1] &= ~1;
    self->f34   = (u32) &data_ov003_0214f89c;
    self->f30   = (u32) &data_ov003_0214f9e8;
    spriteTable = &data_ov003_0214f8f0;
    if (self->info->f76 == 0) {
        self->f34   = (u32) &data_ov003_0214f880;
        self->f30   = (u32) &data_ov003_0214f998;
        spriteTable = &data_ov003_0214f960;
    }
    SpriteGroup_AddFromTable((u8 *) self + 8, spriteTable, 4);
    self->arr->c[4]->w[5] = (self->arr->c[4]->w[5] & ~0xc00) | 0x800;
    self->arr->c[5]->w[5] = (self->arr->c[5]->w[5] & ~0xc00) | 0x800;
    self->arr->c[6]->w[5] = (self->arr->c[6]->w[5] & ~0xc00) | 0x800;
    self->arr->c[7]->w[5] = (self->arr->c[7]->w[5] & ~0xc00) | 0x800;
    CCreateASim_Hair_CreateIcons((u8 *) self);
    colorZones = *(T16 *) &data_ov003_021509a4;
    hairColor  = CActorHero_GetHairColor(((s32 *) ((u8 *) self->info + 0x48))[self->info->f76]);
    if (hairColor != -1) {
        CActorHero_GetHairColor(((s32 *) ((u8 *) self->info + 0x48))[self->info->f76]);
    }
    CCreateASim_SetHairColor(self->info, (u16) hairColor);
    posX                     = colorZones.p[hairColor].x << 12;
    fr[4]                    = posX;
    fr[10]                   = posX;
    self->arr->c[0]->w[0x14] = posX;
    posY                     = colorZones.p[hairColor].y << 12;
    fr[5]                    = posY;
    fr[11]                   = posY;
    self->arr->c[0]->w[0x15] = posY;
    self->f3c                = CActorHero_GetPartVariant(((s32 *) ((u8 *) self->info + 0x48))[self->info->f76], 0);
    CCreateASim_Hair_UpdateSelection((u8 *) self, 1, self->f3e);
    self->arr->c[2]->w[1] &= ~1;
    self->arr->c[3]->w[1] &= ~1;
    if (self->f38 != 0) {
        self->arr->c[2]->w[1] |= 1;
    }
    if (self->f38 < 7) {
        self->arr->c[3]->w[1] |= 1;
    }
    if (self->info->f74 == 6) {
        SpriteGroup_AddFromTable((u8 *) self + 8, &data_ov003_0214faa4, 4);
        self->arr->c[10]->w[1] &= ~1;
        self->arr->c[11]->w[1] &= ~1;
        fr[0]                     = 0x10000;
        fr[6]                     = 0x10000;
        self->arr->c[8]->w[0x14]  = 0x10000;
        fr[1]                     = 0x10000;
        fr[7]                     = 0x10000;
        self->arr->c[9]->w[0x14]  = 0x10000;
        fr[2]                     = 0x10000;
        fr[8]                     = 0x10000;
        self->arr->c[10]->w[0x14] = 0x10000;
        fr[3]                     = 0x10000;
        fr[9]                     = 0x10000;
        self->arr->c[11]->w[0x14] = 0x10000;
    }
    return self;
}

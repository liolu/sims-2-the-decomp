/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[4];
} P8;
typedef struct {
    u16 h[6];
} H6;
typedef struct {
    u8 icon, on, col;
} Item;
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
    } bt[0x12];
    s32 sim[11];
    u16 f74;
    u16 f76;
} Info;
typedef struct Obj {
    u32 vt;
    Info *info;
    Arr *arr;
    u8 pad[0x2c];
    u16 f38;
    u16 f3a;
    u16 f3c;
    u16 f3e;
} Obj;

s32 CCreateASim_HitTest(void *a, s32 b, u8 *c, s32 d, s32 e, s32 f);
s32 CActorHero_GetHairAccessoryColor(s32 a);
void CCreateASim_SetHairAccessoryColor(void *a, s32 b);
s32 CActorHero_GetPartVariant(s32 a, s32 b);
void CCreateASim_SetHairStyle(void *a, s32 b);
extern u8 data_ov003_02150ab8;
extern u16 data_ov003_02150ac0;
extern u16 data_ov003_02150acc;
extern u8 gHairStyles[][3];

/* Applies to the Sim the hairstyle and accessory color of the touched cell. If placeOnly is non-zero, only places
 * the frame on cell cell. */
s32 CCreateASim_Hair_UpdateSelection(Obj *self, s32 placeOnly, s32 cell) {
    P8 zones;
    volatile s32 fr[8];
    H6 femaleColors;
    H6 maleColors;
    s32 changed;
    s32 touched;
    s32 variant;
    s32 posX;
    s32 posY;
    u16 color;

    changed      = 0;
    zones        = *(P8 *) &data_ov003_02150ab8;
    femaleColors = *(H6 *) &data_ov003_02150ac0;
    maleColors   = *(H6 *) &data_ov003_02150acc;
    if (placeOnly != 0) {
        posX                     = zones.p[cell].x << 12;
        fr[0]                    = posX;
        fr[4]                    = posX;
        self->arr->c[1]->w[0x14] = posX;
        posY                     = zones.p[cell].y << 12;
        fr[1]                    = posY;
        fr[5]                    = posY;
        self->arr->c[1]->w[0x15] = posY;
        self->arr->c[1]->w[1] |= 1;
        return 1;
    }
    touched = CCreateASim_HitTest(self->info, 4, (u8 *) &zones, 0x30, 0x38, 1);
    if (touched != -1) {
        self->f3a                         = touched;
        self->f3e                         = self->f3a;
        self->info->bt[self->info->f76].a = self->f3e;
        self->info->bt[self->info->f76].b = self->f38;
        if (self->f3a > 1) {
            self->f3a = self->f3a + 7;
        }
        self->f3a = self->f3a + self->f38;
        self->f3c = gHairStyles[self->f3a][0];
        if (((Item *) gHairStyles)[self->f3a].on != 0xff) {
            color = femaleColors.h[((Item *) gHairStyles[self->f3a])->col - 1];
            if (self->info->f76 == 1) {
                color = maleColors.h[((Item *) gHairStyles[self->f3a])->col - 1];
            }
            if (color != CActorHero_GetHairAccessoryColor(self->info->sim[*(u16 *) ((u8 *) self->info + 0x76)])) {
                CCreateASim_SetHairAccessoryColor(self->info, color);
            }
        } else {
            CCreateASim_SetHairAccessoryColor(self->info, 0xffff);
        }
        variant = CActorHero_GetPartVariant(self->info->sim[self->info->f76], 0);
        if (self->f3c != variant) {
            CCreateASim_SetHairStyle(self->info, self->f3c);
        }
        posX                     = zones.p[touched].x << 12;
        fr[2]                    = posX;
        fr[6]                    = posX;
        self->arr->c[1]->w[0x14] = posX;
        posY                     = zones.p[touched].y << 12;
        fr[3]                    = posY;
        fr[7]                    = posY;
        self->arr->c[1]->w[0x15] = posY;
        self->arr->c[1]->w[1] |= 1;
        changed = 1;
    }
    return changed;
}

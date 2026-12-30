/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "globals.h"
#include "m2c.h"

s32 CActorHero_GetSkinTone(s32);
s32 CCreateASim_HitTest(void *, s32, u8 *, s32, s32, s32);
void CCreateASim_SetSkinTone(void *, u16);

typedef struct {
    u8 x;
    u8 y;
} P2;
typedef struct {
    P2 p[4];
} T8;
typedef struct FuncOv003_0214d5e4Fx {
    s32 v;
} FuncOv003_0214d5e4Fx;

static inline void FuncOv003_0214d5e4Init(FuncOv003_0214d5e4Fx *p, s32 v) {
    p->v = v;
}

static inline s32 FuncOv003_0214d5e4Get(FuncOv003_0214d5e4Fx b) {
    return b.v;
}

/* Picks the touched skin tone among four and moves the frame. If placeOnly is non-zero, only places the frame on
 * the current tone. */
s32 CCreateASim_Name_UpdateSkinTone(CCreateASim_Name *self, s32 placeOnly) {
    s32 changed = 0;
    T8 zones    = *(T8 *) &data_ov003_02150b24;
    FuncOv003_0214d5e4Fx a;
    FuncOv003_0214d5e4Fx b;
    FuncOv003_0214d5e4Fx c;
    FuncOv003_0214d5e4Fx d;
    s32 touched;
    s32 tone;
    u8 *menu;

    if (placeOnly != 0) {
        menu = self->menu;
        tone = CActorHero_GetSkinTone(*(s32 *) (menu + *(u16 *) (menu + 0x76) * 4 + 0x48));
        FuncOv003_0214d5e4Init(&a, zones.p[tone].x << 12);
        *(s32 *) (*(u8 **) (self->sprites) + 0x50) = FuncOv003_0214d5e4Get(a);
        menu                                       = self->menu;
        tone = CActorHero_GetSkinTone(*(s32 *) (menu + *(u16 *) (menu + 0x76) * 4 + 0x48));
        FuncOv003_0214d5e4Init(&b, zones.p[tone].y << 12);
        *(s32 *) (*(u8 **) (self->sprites) + 0x54) = FuncOv003_0214d5e4Get(b);
        return 1;
    }

    touched = CCreateASim_HitTest(self->menu, 4, (u8 *) &zones, 0x12, 0x24, 1);
    if (touched != -1) {
        menu = self->menu;
        if (touched != CActorHero_GetSkinTone(*(s32 *) (menu + *(u16 *) (menu + 0x76) * 4 + 0x48))) {
            CCreateASim_SetSkinTone(self->menu, (u16) touched);
            changed = 1;
            FuncOv003_0214d5e4Init(&c, zones.p[touched].x << 12);
            *(s32 *) (*(u8 **) (self->sprites) + 0x50) = FuncOv003_0214d5e4Get(c);
            FuncOv003_0214d5e4Init(&d, zones.p[touched].y << 12);
            *(s32 *) (*(u8 **) (self->sprites) + 0x54) = FuncOv003_0214d5e4Get(d);
        }
    }
    return changed;
}

/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 data_ov003_021509e4;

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

/* Picks the touched skin tone among four and moves the frame. If placeOnly is non-zero, only places the frame on
 * the current tone. */
s32 CCreateASim_Name_UpdateSkinTone(CCreateASim_Name *self, s32 placeOnly) {
    s32 changed = 0;
    T8 zones    = *(T8 *) &data_ov003_021509e4;
    volatile s32 sv[8];
    s32 touched;
    s32 tone;
    s32 v;
    s32 w;
    u8 *menu;
    u8 *q;

    if (placeOnly != 0) {
        menu                = self->menu;
        tone                = CActorHero_GetSkinTone(*(s32 *) (menu + *(u16 *) (menu + 0x76) * 4 + 0x48));
        v                   = zones.p[tone].x << 12;
        sv[0]               = v;
        sv[4]               = v;
        q                   = *(u8 **) (self->sprites);
        *(s32 *) (q + 0x50) = v;
        menu                = self->menu;
        tone                = CActorHero_GetSkinTone(*(s32 *) (menu + *(u16 *) (menu + 0x76) * 4 + 0x48));
        w                   = zones.p[tone].y << 12;
        sv[1]               = w;
        sv[5]               = w;
        q                   = *(u8 **) (self->sprites);
        *(s32 *) (q + 0x54) = w;
        return 1;
    }

    touched = CCreateASim_HitTest(self->menu, 4, (u8 *) &zones, 0x12, 0x24, 1);
    if (touched != -1) {
        menu = self->menu;
        if (touched != CActorHero_GetSkinTone(*(s32 *) (menu + *(u16 *) (menu + 0x76) * 4 + 0x48))) {
            CCreateASim_SetSkinTone(self->menu, (u16) touched);
            changed             = 1;
            v                   = zones.p[touched].x << 12;
            sv[2]               = v;
            sv[6]               = v;
            q                   = *(u8 **) (self->sprites);
            *(s32 *) (q + 0x50) = v;
            w                   = zones.p[touched].y << 12;
            sv[3]               = w;
            sv[7]               = w;
            q                   = *(u8 **) (self->sprites);
            *(s32 *) (q + 0x54) = w;
        }
    }
    return changed;
}

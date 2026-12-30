/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
typedef struct {
    u32 v[2];
} P2;

s32 CActorHero_GetSpecialOutfit(u32);
void CCreateASim_SetHairStyle(u8 *, s32);
void CActorHero_LoadHairTexture(u32);
void CCreateASim_SetSpecialOutfit(u8 *, s32);
s32 CActorHero_GetPartVariant(u32, s32);
void CCreateASim_SetTopVariant(u8 *, s32);
u16 CActorHero_GetTopTexture(u32);
void CCreateASim_SetTopTexture(u8 *, s32);
u16 CActorHero_GetTopColorA(u32);
void CCreateASim_SetTopColorA(u8 *, s32);
u16 CActorHero_GetTopColorB(u32);
void CCreateASim_SetTopColorB(u8 *, s32);
extern P2 data_ov003_02150bac;
extern P2 data_ov003_02150bb4;

/* Removes the special outfit, then applies to the Sim the 6-byte top piece arg1: model variant, texture and two
 * colors. */
void CCreateASim_Threads_ApplyTop(CCreateASim_Threads *self, u8 *arg1) {
    u32 gender;
    P2 tablesA;
    P2 tablesB;
    u32 *table;
    s32 current;
    s32 variant;
    s32 color;
    u16 r6;

    current = CActorHero_GetSpecialOutfit(*(u32 *) (self->menu + *(u16 *) (self->menu + 0x76) * 4 + 0x48));
    if (current != 0) {
        if (current == 1) {
            CCreateASim_SetHairStyle(self->menu, 0);
            CActorHero_LoadHairTexture(*(u32 *) (self->menu + *(u16 *) (self->menu + 0x76) * 4 + 0x48));
        }
        CCreateASim_SetSpecialOutfit(self->menu, 0);
    }
    current = CActorHero_GetPartVariant(*(u32 *) (self->menu + *(u16 *) (self->menu + 0x76) * 4 + 0x48), 1);
    variant = (u32) (*(u16 *) (arg1 + 2) << 18) >> 30;
    if (variant != current) {
        CCreateASim_SetTopVariant(self->menu, variant);
    }
    gender  = *(volatile u16 *) (self->menu + 0x76);
    tablesA = data_ov003_02150bac;
    tablesB = data_ov003_02150bb4;
    table   = (u32 *) tablesA.v[gender];
    if (((u32) (*(u16 *) (arg1 + 2) << 16) >> 30) == 1) {
        table = (u32 *) tablesB.v[gender];
    }
    r6 = *(u16 *) ((u8 *) table + arg1[1] * 2);
    if (r6 != CActorHero_GetTopTexture(*(u32 *) (self->menu + *(u16 *) (self->menu + 0x76) * 4 + 0x48))) {
        CCreateASim_SetTopTexture(self->menu, r6);
    }
    current = CActorHero_GetTopColorA(*(u32 *) (self->menu + *(u16 *) (self->menu + 0x76) * 4 + 0x48));
    color   = (u32) (*(u16 *) (arg1 + 2) << 26) >> 26;
    if (color != current) {
        CCreateASim_SetTopColorA(self->menu, color);
    }
    current = CActorHero_GetTopColorB(*(u32 *) (self->menu + *(u16 *) (self->menu + 0x76) * 4 + 0x48));
    color   = (u32) (*(u16 *) (arg1 + 4) << 26) >> 26;
    if (color == current) {
        return;
    }
    if (color == 0x3F) {
        color = 0xFFFF;
    }
    CCreateASim_SetTopColorB(self->menu, color);
}

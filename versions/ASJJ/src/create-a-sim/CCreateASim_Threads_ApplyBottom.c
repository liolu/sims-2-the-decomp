/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct A {
    u8 p;
    u8 idx;
    u16 a : 6;
    u16 b : 6;
    u16 c : 2;
    u16 d : 2;
    u16 e0 : 6;
    u16 e : 6;
    u16 e1 : 4;
} A;
typedef struct P2 {
    s32 a;
    s32 b;
} P2;
extern P2 data_ov003_021506cc;
extern P2 data_ov003_021506d4;
s32 CActorHero_GetPartVariant(s32, s32);
u16 CActorHero_GetBottomTexture(s32);
u16 CActorHero_GetBottomColorA(s32);
u16 CActorHero_GetBottomColorC(s32);
u16 CActorHero_GetBottomColorB(s32);
void CCreateASim_SetBottomVariant(u8 *, s32);
void CCreateASim_SetBottomTexture(u8 *, s32);
void CCreateASim_SetBottomColorA(u8 *, s32);
void CCreateASim_SetBottomColorC(u8 *, s32);
void CCreateASim_SetBottomColorB(u8 *, s32);

/* Applies to the Sim the 6-byte bottom piece arg1: model variant, texture and three colors (0x3F = none), changing
 * only what differs. */
void CCreateASim_Threads_ApplyBottom(CCreateASim_Threads *self, A *arg1) {
    P2 tablesA;
    P2 tablesB;
    u8 *menu;
    s32 tmp;
    u32 value;
    u16 r6;
    s32 gender;

    menu  = self->menu;
    value = CActorHero_GetPartVariant(*(s32 *) (menu + *(u16 *) (menu + 0x76) * 4 + 0x48), 2);
    if (arg1->c != value) {
        CCreateASim_SetBottomVariant(self->menu, arg1->c);
    }
    menu    = self->menu;
    gender  = *(u16 *) (menu + 0x76);
    tablesA = data_ov003_021506cc;
    tablesB = data_ov003_021506d4;
    tmp     = ((s32 *) &tablesA)[gender];
    if (arg1->d == 1) {
        tmp = ((s32 *) &tablesB)[gender];
    }
    r6 = *(u16 *) ((u8 *) tmp + (arg1->idx << 1));
    if (r6 != CActorHero_GetBottomTexture(*(s32 *) (menu + *(u16 *) (menu + 0x76) * 4 + 0x48))) {
        CCreateASim_SetBottomTexture(self->menu, r6);
    }
    menu  = self->menu;
    value = CActorHero_GetBottomColorA(*(s32 *) (menu + *(u16 *) (menu + 0x76) * 4 + 0x48));
    if (arg1->a != value) {
        CCreateASim_SetBottomColorA(self->menu, arg1->a);
    }
    menu  = self->menu;
    tmp   = CActorHero_GetBottomColorC(*(s32 *) (menu + *(u16 *) (menu + 0x76) * 4 + 0x48));
    value = arg1->e;
    if (value != tmp) {
        if (value == 0x3F) {
            value = 0xFFFF;
        }
        CCreateASim_SetBottomColorC(self->menu, value);
    }
    menu  = self->menu;
    tmp   = CActorHero_GetBottomColorB(*(s32 *) (menu + *(u16 *) (menu + 0x76) * 4 + 0x48));
    value = arg1->b;
    if (value == tmp) {
        return;
    }
    if (value == 0x3F) {
        value = 0xFFFF;
    }
    CCreateASim_SetBottomColorB(self->menu, value);
}

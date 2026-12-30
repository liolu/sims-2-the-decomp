/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void Text_SetFont(s32 a, s32 b, s32 c);
void *Text_GetString(s32 a);
void Text_DrawLine(s32 a, s32 b, s32 c, void *d, s32 e);
s32 CCreateASim_HitTest(void *a, s32 b, u8 *c, s32 d, s32 e, s32 f);
s32 CActorHero_GetHairColor(s32 a);
void CCreateASim_SetHairColor(u8 *a, s32 b);
void CCreateASim_SetHairStyle(u8 *a, s32 b);
s32 CCreateASim_Hair_UpdateSelection(u8 *a, s32 b, s32 c);
s32 CCreateASim_Hair_UpdateArrows(u8 *a);
s32 CCreateASim_Hair_CheckButtons(u8 *a);
u8 *Game_GetPreviousMenu(s32 a, s32 b);
void Game_OpenMenuOnOtherScreen(s32 a, s32 b, s32 c, s32 d, s32 e);
void Game_OpenMenuOnCurrentScreen(s32 a, s32 b, s32 c, s32 d, s32 e);
void CActorSprite_SetFrame(s32 a, s32 b);
extern u8 data_ov003_02150604;
extern u8 gGame;

typedef struct {
    u8 b[16];
} B16;

/* Hair page: eight colors, hairstyles and scrolling. When opened from the mirror (page 6), cancel restores the
 * original hairstyle and color. */
void CCreateASim_Hair_Update(CCreateASim_Hair *self) {
    volatile s32 tmp[4];
    B16 zones;
    u8 *src;
    u8 *dst;
    s32 i;
    s32 color;
    s32 handled;
    s32 current;
    s32 ka;
    s32 kb;
    u8 *sprites;
    u8 *upSprite;
    u8 *downSprite;
    u8 *prevMenu;
    s32 posX;
    s32 posY;
    u8 b1;
    u8 b0;

    Text_SetFont(3, 0, -1);
    if (*(u16 *) (self->menu + 0x74) == 6) {
        Text_DrawLine(1, 0x96, 0xd, Text_GetString(0x272), 1);
    } else {
        Text_DrawLine(1, 0x96, 0xd, Text_GetString(0x7e1), 1);
    }
    if (self->choice == 0) {
        handled = 0;
        zones   = *(B16 *) &data_ov003_02150604;
        color   = CCreateASim_HitTest(self->menu, 8, zones.b, 0x17, 0x17, 1);
        if (color != -1) {
            current = CActorHero_GetHairColor(*(s32 *) (self->menu + *(u16 *) (self->menu + 0x76) * 4 + 0x48));
            if (color != current) {
                CCreateASim_SetHairColor(self->menu, (u16) color);
                handled                                        = 1;
                posX                                           = zones.b[color * 2] << 12;
                tmp[0]                                         = posX;
                tmp[2]                                         = posX;
                *(s32 *) (*(u8 **) (self->sprites + 0) + 0x50) = posX;
                posY                                           = zones.b[color * 2 + 1] << 12;
                tmp[1]                                         = posY;
                tmp[3]                                         = posY;
                *(s32 *) (*(u8 **) (self->sprites + 0) + 0x54) = posY;
            }
        }
        if (handled == 0) {
            handled = CCreateASim_Hair_UpdateSelection(((u8 *) self), 0, 0);
        }
        if (handled == 0) {
            handled = CCreateASim_Hair_UpdateArrows(((u8 *) self));
        }
        if (handled == 0) {
            if (*(u16 *) (self->menu + 0x74) == 6) {
                CCreateASim_Hair_CheckButtons(((u8 *) self));
            }
        }
    } else {
        self->closeTimer = self->closeTimer - 1;
        if (self->closeTimer == 0) {
            if (self->choice == 2) {
                CCreateASim_SetHairColor(self->menu, self->oldColor);
                CCreateASim_SetHairStyle(self->menu, self->oldStyle);
            }
            prevMenu = Game_GetPreviousMenu(*(s32 *) &gGame, 0);
            Game_OpenMenuOnOtherScreen(*(s32 *) &gGame, 2, 0xf, *(s32 *) (prevMenu + 8), 0);
            Game_OpenMenuOnCurrentScreen(*(s32 *) &gGame, 0xc, 0, 0, 0);
        } else if (self->closeTimer == 0xf) {
            current  = self->choice >> 1;
            sprites  = self->sprites;
            ka       = current + 8;
            upSprite = *(u8 **) (sprites + ka * 4);
            kb       = current + 10;
            *(u32 *) (upSprite + 4) |= 1;
            sprites    = self->sprites;
            downSprite = *(u8 **) (sprites + kb * 4);
            *(u32 *) (downSprite + 4) &= ~1;
        }
    }
    i       = 0;
    handled = i;
    for (; i < 2; i++) {
        if (((u16 *) ((u8 *) self + 0x40))[i] != 0) {
            ((u16 *) ((u8 *) self + 0x40))[i] = ((u16 *) ((u8 *) self + 0x40))[i] - 1;
            if (((u16 *) ((u8 *) self + 0x40))[i] == 0) {
                CActorSprite_SetFrame(*(s32 *) (self->sprites + (i + 2) * 4), handled);
            }
        }
    }
}

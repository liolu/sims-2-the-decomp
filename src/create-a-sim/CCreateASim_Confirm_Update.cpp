/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 x, y;
} P2;
typedef struct {
    P2 p[4];
} T8;

extern "C" {
extern T8 data_ov003_021509f8;
extern GameState *gState;
extern u8 *gGame;

void Text_SetFont(s32, s32, s32);
s32 Text_GetString(u32);
s32 Text_DrawLine(s32, s32, s32, s32, s32);
void Text_DrawWrapped(s32, s32, s32, s32, s32, s32);
s32 CCreateASim_HitTest(s32, s32, T8 *, s32, s32, s32);
void CActorSprite_SetFrame(u8 *, s32);
void CCreateASim_Confirm_CheckButtons(u8 *);
void Bg_FillMapRect(s32, s32, s32, s32, s32, s32);
void Game_OpenMenuOnOtherScreen(u8 *, s32, s32, s32, s32);
void Game_OpenMenuOnCurrentScreen(u8 *, s32, s32, s32, s32);

/* Last page: choice of one of four aspirations (texts 0x7CA and 0x7CE), stored at State+0x68, then start of the
 * game or return to the title. */
void CCreateASim_Confirm_Update(u8 *self) {
    s32 tmp;
    s32 changed;
    s32 timeLeft;
    T8 zones;

    Text_SetFont(3, 0, -1);
    if (((CCreateASim_Confirm *) self)->titleDrawn == 0) {
        ((CCreateASim_Confirm *) self)->titleDrawn = 1;
        Text_DrawLine(1, 0x94, 0x8c, Text_GetString(0x7e5), 1);
    }
    if (((CCreateASim_Confirm *) self)->needsRedraw == 1) {
        ((CCreateASim_Confirm *) self)->needsRedraw = 0;
        tmp = Text_DrawLine(0x32, 0x93, 0xa, Text_GetString(((CCreateASim_Confirm *) self)->aspiration + 0x7ca), 1);
        Text_DrawWrapped(tmp, 0x3c, 0x50, 0xaa, Text_GetString(((CCreateASim_Confirm *) self)->aspiration + 0x7ce), 0);
    }
    if (((CCreateASim_Confirm *) self)->choice == 0) {
        zones = data_ov003_021509f8;
        tmp   = CCreateASim_HitTest(((CCreateASim_Confirm *) self)->menu, 4, &zones, 0x2c, 0x34, 1);
        if (tmp != -1 && (u8) tmp != ((CCreateASim_Confirm *) self)->aspiration) {
            CActorSprite_SetFrame(
                *(u8 **) ((u8 **) ((CCreateASim_Confirm *) self)->sprites + ((CCreateASim_Confirm *) self)->aspiration), 0);
            ((CCreateASim_Confirm *) self)->aspiration = tmp;
            CActorSprite_SetFrame(
                *((u8 **) ((CCreateASim_Confirm *) self)->sprites + ((CCreateASim_Confirm *) self)->aspiration), 1);
            changed = 1;
        } else {
            changed = 0;
        }
        if (changed == 0) {
            CCreateASim_Confirm_CheckButtons(self);
            return;
        }
        Bg_FillMapRect(0, 6, 0, 0x18, 0x10, 0);
        ((CCreateASim_Confirm *) self)->needsRedraw = 1;
        return;
    }
    ((CCreateASim_Confirm *) self)->closeTimer = ((CCreateASim_Confirm *) self)->closeTimer - 1;
    timeLeft                                   = ((CCreateASim_Confirm *) self)->closeTimer;
    if (timeLeft == 0) {
        if (((CCreateASim_Confirm *) self)->choice == 1) {
            gState->aspiration = ((CCreateASim_Confirm *) self)->aspiration;
            Game_OpenMenuOnOtherScreen(gGame, 2, 5, 5, 8);
            Game_OpenMenuOnCurrentScreen(gGame, 0xc, 0, 0, 0);
            return;
        }
        Game_OpenMenuOnOtherScreen(gGame, 0x18, 0, 0, 0);
        Game_OpenMenuOnCurrentScreen(gGame, 0, 0, 0, 0);
        return;
    }
    if (timeLeft != 0xf) {
        return;
    }
    {
        u8 **sprites;
        sprites = (u8 **) ((CCreateASim_Confirm *) self)->sprites;
        *(u32 *) (sprites[((CCreateASim_Confirm *) self)->choice + 3] + 4) |= 1;
        sprites = (u8 **) ((CCreateASim_Confirm *) self)->sprites;
        *(u32 *) (sprites[((CCreateASim_Confirm *) self)->choice + 5] + 4) &= ~1;
    }
}
}

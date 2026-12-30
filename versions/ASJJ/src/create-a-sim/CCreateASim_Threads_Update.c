/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gGame[];

s32 CCreateASim_Threads_UpdateCategory(u8 *);
s32 CCreateASim_Threads_UpdateSelection(u8 *);
s32 CCreateASim_Threads_UpdateArrows(u8 *);
void CCreateASim_Threads_CheckButtons(u8 *);
void CCreateASim_SetSpecialOutfit(u8 *, s32);
void CActorSprite_SetFrame(u8 *, s32);
void Text_SetFont(s32, s32, s32);
s32 Text_GetString(s32);
void Text_DrawLine(s32, s32, s32, s32, s32);
u8 *Game_GetPreviousMenu(s32, s32);
void Game_OpenMenuOnOtherScreen(s32, s32, s32, s32, s32);
void Game_OpenMenuOnCurrentScreen(s32, s32, s32, s32, s32);

/* Clothing page (text 0x7E3): categories, items and scrolling; opened by the dresser (page 7), accepting or
 * cancelling returns to the game. */
void CCreateASim_Threads_Update(u8 *self) {
    s32 result;
    s32 i;
    s32 z;
    u8 *ptr;

    if (self[0x22] == 0) {
        self[0x22] = 1;
        Text_SetFont(3, 0, -1);
        result = Text_GetString(0x7e3);
        Text_DrawLine(1, 0xa2, 0xc, result, 1);
    }

    if (self[0x1f] == 0) {
        result = CCreateASim_Threads_UpdateCategory(self);
        if (result == 0) {
            result = CCreateASim_Threads_UpdateSelection(self);
        }
        if (result == 0) {
            result = CCreateASim_Threads_UpdateArrows(self);
        }
        if (result == 0 && *(u16 *) (*(u8 **) (self + 4) + 0x74) == 7) {
            CCreateASim_Threads_CheckButtons(self);
        }
    } else {
        self[0x20] = self[0x20] - 1;
        if (self[0x20] == 0) {
            if (self[0x1f] == 2) {
                *(u8 *) (*(u8 **) (self + 4) + 0x40) = 0xfe;
                CCreateASim_SetSpecialOutfit(*(u8 **) (self + 4), self[0x23]);
            }
            ptr = *(u8 **) (self + 4);
            if (ptr[0x40] == 1) {
                ptr[0x40] = 0;
            }
            ptr = Game_GetPreviousMenu(*(s32 *) gGame, 0);
            Game_OpenMenuOnOtherScreen(*(s32 *) gGame, 2, 0x11, *(s32 *) (ptr + 8), 0);
            Game_OpenMenuOnCurrentScreen(*(s32 *) gGame, 0xc, 0, 0, 0);
        } else if (self[0x20] == 0xf) {
            result = self[0x1f] >> 1;
            *(s32 *) (*(u8 **) (*(u8 **) (self + 8) + (result + 0xf) * 4) + 4) |= 1;
            *(s32 *) (*(u8 **) (*(u8 **) (self + 8) + (result + 0x11) * 4) + 4) &= ~1;
        }
    }

    i = 0;
    z = i;
    do {
        if (((u16 *) (self + 0x1a))[i] != 0) {
            ((u16 *) (self + 0x1a))[i] = ((u16 *) (self + 0x1a))[i] - 1;
            if (((u16 *) (self + 0x1a))[i] == 0) {
                CActorSprite_SetFrame(*(u8 **) (*(u8 **) (self + 8) + (i + 6) * 4), z);
            }
        }
        i += 1;
    } while (i < 2);
}

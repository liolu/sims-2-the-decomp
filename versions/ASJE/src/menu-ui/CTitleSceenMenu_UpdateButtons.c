/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

s32 Sound_Play(s32 a);
void Player_ResetName(u8 *a);
void Game_OpenMenu(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void Music_Play(s32 a);
extern StylusState *gStylus;
extern GameState *gState;
extern s32 gGame;
extern s16 data_ov016_0214aa2c[];
extern s16 data_ov016_0214aa24[];

/* State 3 of the title screen: handles the 4 touch buttons, 0 create a Sim (menu 0xA), 1 load (0x19), 2 options
 * (0x1C), 3 wireless (0x1B). */
void CTitleSceenMenu_UpdateButtons(u8 *self) {
    u8 i;
    s32 touchX;
    s32 touchY;
    u8 *sprite;

    if (((u32) (gStylus->touching << 27)) >> 31) {
        i                     = 0;
        self[0x24]            = 0;
        *(s8 *) (self + 0x26) = -1;
        touchX                = gStylus->x;
        touchY                = gStylus->y;
        do {
            if (touchX <= data_ov016_0214aa24[i] && touchX >= data_ov016_0214aa24[i] - 0x19 &&
                touchY >= data_ov016_0214aa2c[i] && touchY <= data_ov016_0214aa2c[i] + 0x19) {
                Sound_Play(0x159);
                self[0x26] = i;
                break;
            }
            i = i + 1;
        } while (i < 4);
    }
    if (((u32) (gStylus->touching << 29)) >> 31) {
        self[0x24] = self[0x24] + 1;
        if (self[0x24] != 0 && (s8) self[0x26] != -1) {
            sprite = *(u8 **) (self + (s8) self[0x26] * 4 + 0x28);
            *(u32 *) (sprite + 4) &= ~1;
            sprite = *(u8 **) (self + (s8) self[0x26] * 4 + 0x38);
            *(u32 *) (sprite + 4) |= 1;
            switch ((s8) self[0x26]) {
                case 0:
                    Player_ResetName(gState->player);
                    Game_OpenMenu(gGame, 9, 0, 0, 0, 0);
                    Game_OpenMenu(gGame, 0xa, 1, 0, 0, 0);
                    return;
                case 1:
                    Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
                    Game_OpenMenu(gGame, 0x19, 1, 0, 0, 0);
                    return;
                case 2:
                    Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
                    Game_OpenMenu(gGame, 0x1c, 1, 0, 0, 0);
                    return;
                case 3:
                    Music_Play(0xc);
                    Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
                    Game_OpenMenu(gGame, 0x1b, 1, 0, 0, 0);
                    return;
                case 4:
                    Game_OpenMenu(gGame, 0x2e, 0, 0, 0, 0);
                    Game_OpenMenu(gGame, 0x1e, 1, 0, 0, 0);
                    return;
            }
        }
    }
    if (((u32) (gStylus->touching << 26)) >> 31) {
        i = 0;
        do {
            sprite = *(u8 **) (self + i * 4 + 0x28);
            *(u32 *) (sprite + 4) |= 1;
            sprite = *(u8 **) (self + i * 4 + 0x38);
            *(u32 *) (sprite + 4) &= ~1;
            i = i + 1;
        } while (i < 4);
    }
}

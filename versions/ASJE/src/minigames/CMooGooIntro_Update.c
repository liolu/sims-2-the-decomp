/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gGame;
M2C_UNK Game_OpenMenu(s32, s32, s32, s32, s32, s32);

/* If the main screen is menu 2 and button +0x24 is touched, starts the Moogoo Monkey game (menu 0x16). */
void CMooGooIntro_Update(CMooGooIntro *self) {
    u8 *popup   = *(u8 **) &gGame;
    u8 *topMenu = *(u8 **) (popup + 0xDA8);
    s32 menuId;
    u8 *button;
    u8 clicked;

    if (topMenu != 0) {
        menuId = *(s32 *) (topMenu + 4);
    } else {
        menuId = 0x32;
    }
    if (menuId != 2) {
        return;
    }
    button       = self->startButton;
    clicked      = button[0x8C];
    button[0x8C] = 0;
    if (clicked == 0) {
        return;
    }
    Game_OpenMenu(*(s32 *) &gGame, 0x16, 1, 0, 0, 0);
}

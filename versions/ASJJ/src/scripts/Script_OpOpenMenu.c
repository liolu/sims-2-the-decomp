/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);
extern M2C_UNK gGame;

/* Script command 0x10: opens menu p0 with parameters p1 and p2, on the bottom screen except for the game map (menu
 * 2). */
void Script_OpOpenMenu(s32 unused, u8 *params) {
    s32 onBottomScreen = 0;
    if (params[0] != 2) {
        onBottomScreen = 1;
    }
    Game_OpenMenu(*(s32 *) &gGame, params[0], onBottomScreen, params[1], params[2], 0);
}

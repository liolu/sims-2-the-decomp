/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK gScreen;

/* Requests opening menu menu with param1 to param3 on the current screen. */
void Game_OpenMenuOnCurrentScreen(u8 *game, s32 menu, s32 param1, s32 param2, s32 param3) {
    u8 *p                = game + (*(s32 *) &gScreen << 5);
    *(s32 *) (p + 0xDF0) = menu;
    *(s32 *) (p + 0xDF4) = param1;
    *(s32 *) (p + 0xDF8) = param2;
    *(s32 *) (p + 0xDFC) = param3;
}

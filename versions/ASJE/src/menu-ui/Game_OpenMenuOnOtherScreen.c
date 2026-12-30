/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 gScreen;

/* Requests opening menu menu with param1 to param3 on the screen opposite the current one. */
void Game_OpenMenuOnOtherScreen(s32 game, s32 menu, s32 param1, s32 param2, s32 param3) {
    void *request;

    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    request                           = (void *) ((u8 *) game + (gScreen << 5));
    *(s32 *) ((u8 *) request + 0xDF0) = menu;
    *(s32 *) ((u8 *) request + 0xDF4) = param1;
    *(s32 *) ((u8 *) request + 0xDF8) = param2;
    *(s32 *) ((u8 *) request + 0xDFC) = param3;
    if (gScreen == 0) {
        gScreen = 1;
        return;
    }
    gScreen = 0;
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Game_OpenMenu(void *, s32, s32, s32, s32, s32);

extern void *gGame;

/* Script command 0x0F: changes room, p0 = room and p1 = entrance, by reopening CMap (menu 2) and the player's
 * console (menu 12). */
void Script_OpGoToRoom(void *context, u8 *params) {
    Game_OpenMenu(gGame, 2, 0, 4, params[0], params[1]);
    Game_OpenMenu(gGame, 12, 1, 0, 0, 0);
}

/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u8 gGame[];

void Game_OpenMenu(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);

/* Asks Game_OpenMenu to open one or two menus, each ignored if its id is 0x32, then finishes. */
void CMenuSwitchController_Update(u8 *self) {
    if (*(s32 *) (self + 0x28) != 0x32) {
        Game_OpenMenu(*(u32 *) gGame, *(u32 *) (self + 0x28), *(u32 *) (self + 0x2C), *(u32 *) (self + 0x30),
                      *(u32 *) (self + 0x34), *(u32 *) (self + 0x38));
    }
    if (*(s32 *) (self + 0x3C) != 0x32) {
        Game_OpenMenu(*(u32 *) gGame, *(u32 *) (self + 0x3C), *(u32 *) (self + 0x40), *(u32 *) (self + 0x44),
                      *(u32 *) (self + 0x48), *(u32 *) (self + 0x4C));
    }
    ((CController *) self)->finished = 1;
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gLoadSave;
extern u8 gGame;
void Game_OpenMenu(s32, s32, s32, s32, s32, s32);

/* Called when the player picks slot slot: stores it at gLoadSave+0xA4 and opens the wireless lobby (menu 30). */
void CWirelessLoadMenu_OnSlotSelected(void *self, s32 slot) {
    *(s32 *) ((u8 *) &gLoadSave + 0xA4) = slot;
    Game_OpenMenu(*(s32 *) &gGame, 46, 0, 0, 0, 0);
    Game_OpenMenu(*(s32 *) &gGame, 30, 1, 0, 0, slot);
}

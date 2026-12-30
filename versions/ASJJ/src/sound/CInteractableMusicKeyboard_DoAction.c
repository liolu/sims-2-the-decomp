/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern u32 gLoadSave;
extern GameWorld *gWorld;
extern CPopupManager *gGame;
extern u32 gScreen;

M2C_UNK Game_ShowPopup();
M2C_UNK CControllerManager_SendMessage();

/* Music mixer: 0x29 make music (message 0xA) or 0x2A a ringtone (message 0xB); popup 0x6E1 if no game has been
 * saved yet. */
u32 CInteractableMusicKeyboard_DoAction(CInteractableMusicKeyboard *self, u32 action) {
    u8 actionId;

    if (*(u32 *) ((u8 *) &gLoadSave + 0xa4) == 0xffffffff) {
        Game_ShowPopup(gGame, 0x6e1, 0xffffffff, 0, 0, 1);
        return 0;
    }
    action = (u32) ((u8 *) self + action);
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    *(u32 *) ((u32) gGame->menuBottom + 0x6c) = 2;
    actionId                                  = *(u8 *) (action + 0x10);
    switch (actionId) {
        case 0x29:
            CControllerManager_SendMessage((u32) self->actor + 0x128, 0xa, (u32) gWorld->player);
            break;
        case 0x2a:
            CControllerManager_SendMessage((u32) self->actor + 0x128, 0xb, (u32) gWorld->player);
            break;
    }
    if (gScreen == 0) {
        gScreen = 1;
    } else {
        gScreen = 0;
    }
    return 6;
}

/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CShowerController_StopShower(void *, M2C_UNK);
M2C_UNK CShowerController_StartShower(void *, M2C_UNK);
M2C_UNK CShowerController_StartCleaning(void *, M2C_UNK);
extern CPopupManager *gGame;

/* 10: gets into or out of the shower depending on +0x2C; 0xF: cleans the shower; 0x15: restores the GPMenu display
 * (menu 12, field +0x6C = 0). */
s32 CShowerController_OnMessage(CShowerController *self, s32 message, M2C_UNK sim) {
    s32 menuType;
    void *menuBottom;

    if ((message != 0xA) && (message != 0x15) && (message != 0xF)) {
        return 0;
    }
    if (message == 0x15) {
        menuBottom = gGame->menuBottom;
        if (menuBottom != NULL) {
            menuType = M2C_FIELD(menuBottom, s32 *, 4);
        } else {
            menuType = 0x32;
        }
        if (menuType == 0xC) {
            M2C_FIELD(menuBottom, s32 *, 0x6C) = 0;
        }
        return 0;
    }
    if (message == 0xF) {
        CShowerController_StartCleaning(self, sim);
    } else if (self->isShowering == 0) {
        CShowerController_StartShower(self, sim);
        self->isShowering = 1U;
    } else {
        CShowerController_StopShower(self, sim);
        self->isShowering = 0U;
    }
    return 0;
}

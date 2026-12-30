/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK CMusicGame_Tick(void *, M2C_UNK);
extern CPopupManager *gGame;

/* Music player callback during the mixer: on event 4 (marker), passes the beat beat to CMusicGame_Tick if the
 * current menu is 18. */
void CMusicGame_OnPlayerEvent(s32 event, s32 arg1, M2C_UNK beat) {
    s32 menuId;
    void *menuBottom;

    if (event != 4) {
        return;
    }
    menuBottom = gGame->menuBottom;
    if (menuBottom != NULL) {
        menuId = M2C_FIELD(menuBottom, s32 *, 4);
    } else {
        menuId = 0x32;
    }
    if (menuId != 0x12) {
        return;
    }
    CMusicGame_Tick(menuBottom, beat);
}

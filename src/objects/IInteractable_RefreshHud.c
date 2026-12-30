/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct Unk0208b2dc {
    s32 unk0;
    s32 state;
} Unk0208b2dc;

extern CPopupManager *gGame;
void GPMenu_CCore_RefreshTarget(void *, s32);

/* If the current menu is the GPMenu (12), redraws the object sheet after its actions change, only if it is the
 * displayed target. */
void IInteractable_RefreshHud(s32 *self) {
    Unk0208b2dc *p = (Unk0208b2dc *) gGame->menuBottom;
    s32 menuType;
    if (p != NULL) {
        menuType = p->state;
    } else {
        menuType = 0x32;
    }
    if (menuType != 12) {
        return;
    }
    if (self[1] == 0) {
        return;
    }
    GPMenu_CCore_RefreshTarget(p, self[1]);
}

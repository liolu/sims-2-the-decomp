#include "game.h"
#include "m2c.h"

/* Returns 1 if a message is waiting to be shown (text id at gGame+0xE38 differs from -1). */
s32 Game_HasPendingPopup(CPopupManager *game) {
    if (game->pendingPopupText != -1) {
        return 1;
    }
    return 0;
}

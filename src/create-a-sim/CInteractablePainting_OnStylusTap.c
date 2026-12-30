/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

s32 CInteractablePainting_KeepAsFavorite();
extern CPopupManager *gGame;
extern M2C_UNK data_0213f710;

/* Keeps the painting as favorite; if a favorite already exists, waits until popupResult is 1, probably the "yes"
 * answer of the message. */
s32 CInteractablePainting_OnStylusTap(M2C_UNK arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(&data_0213f710, u8 *, 0x20A) & 1;
    if (temp_r1 == 0) {
        return CInteractablePainting_KeepAsFavorite(arg0, temp_r1);
    }
    if (gGame->popupResult != 1) {
        return 0;
    }
    return CInteractablePainting_KeepAsFavorite(arg0);
}

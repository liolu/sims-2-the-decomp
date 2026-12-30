#include "game.h"
#include "m2c.h"

/* Closes the displayed message: state 3 (slide down) over 8 frames, result 0 at +0xC; call it when a save started
 * by the message is done. */
void CPopupManager_Close(CPopupManager *self) {
    self->popupState  = 3;
    self->unk_1C      = 0;
    self->unk_20      = 8;
    self->popupResult = 0;
}

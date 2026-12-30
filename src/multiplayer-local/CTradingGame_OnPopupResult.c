/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK Card_WritePage(s32, M2C_UNK, s32, s32, s32, M2C_UNK *);
extern M2C_UNK gLoadSave;
extern s32 gCardPages;
extern M2C_UNK CTradingGame_OnPageWritten;

/* When the "saving" message is shown, writes the received item (+0xC4) to the card in slot +0xC0: page type 2 for
 * a song, 1 for a painting. */
void CTradingGame_OnPopupResult(CTradingGame *self) {
    if (self->isSong != 0) {
        Card_WritePage(gCardPages, 2, M2C_FIELD(&gLoadSave, s32 *, 0xA4), self->chosenSlot, self->tradeData,
                       &CTradingGame_OnPageWritten);
        return;
    }
    Card_WritePage(gCardPages, 1, M2C_FIELD(&gLoadSave, s32 *, 0xA4), self->chosenSlot, self->tradeData,
                   &CTradingGame_OnPageWritten);
}

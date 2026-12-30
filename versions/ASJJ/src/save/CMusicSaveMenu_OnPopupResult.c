/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK Card_WritePage(s32, M2C_UNK, s32, u8, s32, M2C_UNK *);
extern M2C_UNK gLoadSave;
extern s32 gCardPages;
extern M2C_UNK CMusicSaveMenu_OnCardWritten;

/* Once the "Saving"message is shown, writes the song into the"mus" page (type 2) of slot +0x28, with a callback
 * for what follows. */
void CMusicSaveMenu_OnPopupResult(CMusicSaveMenu *self) {
    Card_WritePage(gCardPages, 2, M2C_FIELD(&gLoadSave, s32 *, 0xA4), self->saveSlot,
                   M2C_FIELD(M2C_FIELD(self->mixerSession, void **, 0xF4), s32 *, 8), &CMusicSaveMenu_OnCardWritten);
}

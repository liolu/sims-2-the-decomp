/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern "C" void CMusicSaveMenu_OnCardWritten(void);
extern "C" void Card_WritePage(s32, s32, s32, s32, s32, s32);
extern "C" void CPopupManager_Close(void);
extern CPopupManager *gGame;
extern u8 gCardPages;
extern u8 gLoadSave;

/* Card write callback: after the "mus"page, writes the"snd" page (+0x138), then closes the save message the second
 * time. */
extern "C" void CMusicSaveMenu_OnCardWritten(void) {
    u8 *menu;
    s32 slot;
    menu = (u8 *) gGame->menuBottom;
    slot = ((CMusicSaveMenu *) menu)->saveSlot;
    if (slot != 0xff) {
        ((CMusicSaveMenu *) menu)->saveSlot = 0xff;
        Card_WritePage(*(s32 *) &gCardPages, 3, *(s32 *) (&gLoadSave + 0xa4), slot,
                       (s32) ((CMusicSaveMenu *) menu)->compressedSound, (s32) CMusicSaveMenu_OnCardWritten);
    } else {
        CPopupManager_Close();
    }
}

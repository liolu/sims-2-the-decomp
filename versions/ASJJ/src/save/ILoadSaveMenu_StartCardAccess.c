/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 gLoadSave;
extern u8 gCardPages;
void ILoadSaveMenu_WriteNextPage(void);
void Card_WritePage(s32, s32, s32, s32, s32, void *);

/* Starts the asynchronous write of the game page (type 0) into the slot at +0x70, with ILoadSaveMenu_WriteNextPage
 * as callback. */
void ILoadSaveMenu_StartCardAccess(ILoadSaveMenu *self) {
    Card_WritePage(*(s32 *) &gCardPages, 0, self->selectedSlot, 0, *(s32 *) (&gLoadSave + 4),
                   (void *) ILoadSaveMenu_WriteNextPage);
}

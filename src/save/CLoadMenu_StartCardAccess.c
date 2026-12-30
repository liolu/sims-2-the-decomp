/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gLoadSave;
extern u8 gCardPages;
void CLoadMenu_ReadNextPage(void);
void Card_ReadPage(s32, s32, s32, s32, s32, void *);

/* Starts the asynchronous read of the game page (type 0) of the chosen slot, with CLoadMenu_ReadNextPage as
 * callback. */
void CLoadMenu_StartCardAccess(void) {
    Card_ReadPage(*(s32 *) &gCardPages, 0, *(s32 *) (&gLoadSave + 0xA4), 0, *(s32 *) (&gLoadSave + 4),
                  (void *) CLoadMenu_ReadNextPage);
}

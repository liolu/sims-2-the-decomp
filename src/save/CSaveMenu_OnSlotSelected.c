/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gCardPages;
extern u8 gGame;
s32 Card_HasPage(s32, s32, s32, s32);
M2C_UNK Game_ShowPopup(s32, s32, s32, s32, s32, s32);
M2C_UNK ILoadSaveMenu_BeginSave(void *);

/* Called when the player picks slot slot: asks for confirmation (text 0x977) if it already holds a game, else
 * starts saving. */
void CSaveMenu_OnSlotSelected(u8 *self, s32 slot) {
    s32 hasSave;

    hasSave = Card_HasPage(*(s32 *) &gCardPages, 0, slot, 0);
    if (hasSave != 0) {
        Game_ShowPopup(*(s32 *) &gGame, 0x977, -1, 2, 2, 1);
    } else {
        ILoadSaveMenu_BeginSave(self);
    }
}

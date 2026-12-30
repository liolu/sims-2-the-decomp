/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK GPMenu_CTabPockets_Refresh(void *);
M2C_UNK Pocket_RemoveItemAt(s32, s32);

extern GameState *gState;

/* Removes the selected item (+0x74) from the pocket then refreshes the tab. Refused if +8 of the item or +0x10 of
 * its definition is negative. */
void GPMenu_CTabPockets_DiscardItem(GPMenu_CTabPockets *self) {
    u8 *slotPtr;
    s32 itemIndex;
    itemIndex = self->selectedItem;
    if (itemIndex < 0) {
        return;
    }
    slotPtr = (u8 *) self + itemIndex * 4;
    if (*(s32 *) (*(u8 **) (slotPtr + 0x40) + 8) < 0) {
        return;
    }
    if (*(s16 *) (*(u8 **) (slotPtr + 0x58) + 0x10) < 0) {
        return;
    }
    Pocket_RemoveItemAt(((s32) gState) + 0x18, itemIndex);
    GPMenu_CTabPockets_Refresh(self);
}

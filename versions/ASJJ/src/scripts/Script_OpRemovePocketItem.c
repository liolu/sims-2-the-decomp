/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
s32 Pocket_FindItem(s32, u8);
void Pocket_RemoveItemAt(s32, s32);
extern GameState *gState;

/* Script command 0x39: removes item p0 from the pockets if it is there. */
void Script_OpRemovePocketItem(s32 context, u8 *params) {
    s32 slotIndex;
    slotIndex = Pocket_FindItem(((s32) gState) + 0x18, *params);
    if (slotIndex >= 6) {
        return;
    }
    Pocket_RemoveItemAt(((s32) gState) + 0x18, slotIndex);
}

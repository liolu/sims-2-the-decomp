/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 CCreateASim_Threads_UpdateCursor(void *, s32);
void CCreateASim_Threads_ApplyItem(void *, s32);

/* Applies the clothing of the touched slot and remembers the choice per sex and category in the menu; returns 1 if
 * an item was chosen. */
s32 CCreateASim_Threads_UpdateSelection(CCreateASim_Threads *self) {
    s32 result;
    s32 slot;
    u32 category;
    u32 perRow;
    u8 *ip;
    u32 sex;
    u32 vb;
    u32 item;

    result = 0;
    slot   = CCreateASim_Threads_UpdateCursor(self, 0);
    if (slot != -1) {
        if (slot < 3) {
            result = slot + self->scrollPos;
        } else {
            category = self->category;
            if (category <= 1) {
                perRow = (u32) * (u16 *) (self->categories + category * 8 + 4) >> 1;
            } else {
                perRow = (u32) * (u16 *) (self->categories + (category - 2) * 8 + 0x14) >> 1;
            }
            result = perRow + ((slot - 3) + self->scrollPos);
        }
        CCreateASim_Threads_ApplyItem(self, result);
        self->selectedItem = result;
        ip                 = self->menu;
        sex                = *(u16 *) (ip + 0x76);
        vb                 = self->category;
        item               = self->selectedItem;
        ip                 = ip + sex * 0xC;
        ip[vb * 2 + 0x29]  = item;
        result             = 1;
        (self->menu)[0x40] = self->category;
    }
    return result;
}

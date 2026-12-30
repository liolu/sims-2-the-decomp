/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK Bg_ShowLayer(M2C_UNK);
M2C_UNK GPMenu_CTabPockets_LoadItems(void *);
extern M2C_UNK gState;

/* Updates the Pockets tab: shows layer 3 and reloads the items when the pocket has changed (flag State+0x2159). */
void GPMenu_CTabPockets_Update(void *self) {
    u8 *state;
    u8 *pocketData;
    s32 changed;
    Bg_ShowLayer(3);
    state      = *(u8 **) &gState;
    pocketData = state + 0x18;
    pocketData = pocketData + 0x2000;
    if (pocketData[0x141]) {
        pocketData[0x141] = 0;
        changed           = 1;
    } else {
        changed = 0;
    }
    if (changed != 0) {
        GPMenu_CTabPockets_LoadItems(self);
    }
}

/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK GPMenu_CTabPockets_Refresh(s32);

/* If the Pockets tab is open (+0x64 = 1), reloads its items and cancels the selection, for example after eating. */
void GPMenu_CCore_RefreshPockets(GPMenu_CCore *self) {
    if (self->currentTab != 1) {
        return;
    }
    GPMenu_CTabPockets_Refresh(self->unk_38);
}

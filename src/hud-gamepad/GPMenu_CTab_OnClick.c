/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK GPMenu_CCore_SwitchTab(void *, u16);
M2C_UNK Sound_Play(s32);

/* Click on a tab: plays sound 0x16A if the menu is not locked and switches to the tab whose number is at +0xA. */
void GPMenu_CTab_OnClick(GPMenu_CTab *self) {
    if (M2C_FIELD((void *) self->scale.x, s32 *, 0x6C) != 2) {
        Sound_Play(0x16A);
    }
    GPMenu_CCore_SwitchTab((void *) self->scale.x, self->id);
}

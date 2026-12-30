/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK GPMenu_CTabPockets_SelectCountable(s32, u16);
M2C_UNK Sound_Play(s32);

/* Touch on a counted item: plays sound 0x16A and shows its name and description. */
void GPMenu_CCountableButton_OnTouchStart(GPMenu_CCountableButton *self) {
    Sound_Play(0x16A);
    GPMenu_CTabPockets_SelectCountable(self->scale.x, self->id);
}

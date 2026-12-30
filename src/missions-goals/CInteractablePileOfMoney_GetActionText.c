/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Text_SetFirstNumber(M2C_UNK);
M2C_UNK IInteractable_GetActionText(M2C_UNK, M2C_UNK);

/* Returns "Take $100": puts 100 in the text of the base action. */
void CInteractablePileOfMoney_GetActionText(M2C_UNK self, M2C_UNK action) {
    Text_SetFirstNumber(0x64);
    IInteractable_GetActionText(self, action);
}

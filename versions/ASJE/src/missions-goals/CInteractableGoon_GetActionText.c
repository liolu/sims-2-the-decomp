/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK Text_SetFirstNumber(s32);
M2C_UNK Text_GetString(s32);

/* Returns the text of the goon action, with 1500 as the amount for "Payoff" (0x4F). */
void CInteractableGoon_GetActionText(s32 self, s32 action) {
    s32 actionsPtr;
    actionsPtr = self + 0x10;
    if (*(u8 *) (actionsPtr + action) == 0x4F) {
        Text_SetFirstNumber(0x5DC);
    }
    Text_GetString(*(u8 *) (actionsPtr + action) + 0x735);
}

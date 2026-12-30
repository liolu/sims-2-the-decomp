/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK Text_SetFirstNumber(M2C_UNK);
M2C_UNK Text_GetString(s32);

/* Returns the text of the sheriff action, with 200 as the amount for "Bail" (0x5F). */
void CInteractableSheriff_GetActionText(s32 menu, s32 action) {
    s32 actions;
    actions = menu + 0x10;
    if (*(u8 *) (actions + action) == 0x5F) {
        Text_SetFirstNumber(0xC8);
    }
    Text_GetString(*(u8 *) (actions + action) + 0x735);
}

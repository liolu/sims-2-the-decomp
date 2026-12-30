/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Text_GetString(s32);

/* Returns the text of action action: text id 0x735 + the action number read from the list at +0x10. */
void IInteractable_GetActionText(s32 self, s32 action) {
    Text_GetString(M2C_FIELD((self + action), u8 *, 0x10) + 0x735);
}

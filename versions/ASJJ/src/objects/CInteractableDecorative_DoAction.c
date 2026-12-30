/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void IInteractable_DoAction(M2C_UNK, M2C_UNK);
void IInteractableMonthly_DoAction(M2C_UNK, M2C_UNK);

/* Decorative furniture: "Admire" (0x0D) goes through the base action (message 0xA); pick up, move and buy follow
 * IInteractableMonthly. */
void CInteractableDecorative_DoAction(s32 interaction, s32 action) {
    if (M2C_FIELD((interaction + action), u8 *, 0x10) == 0xD) {
        IInteractable_DoAction(interaction, action);
        return;
    }
    IInteractableMonthly_DoAction(interaction, action);
}

/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

M2C_UNK Text_SetFirstNumber(u16);
M2C_UNK IInteractable_GetActionText(M2C_UNK, M2C_UNK);
extern GameState *gState;

/* Puts the amount of the bills (u16 State +0x41EC) into the action text, then returns the normal text. */
void CInteractableBills_GetActionText(M2C_UNK interaction, M2C_UNK action) {
    Text_SetFirstNumber(gState->unk_41EC);
    IInteractable_GetActionText(interaction, action);
}

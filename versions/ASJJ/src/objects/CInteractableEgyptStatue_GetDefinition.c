/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Text_SetThirdNumber(s32);
M2C_UNK ObjectDef_GetObject(u16);
extern GameState *gState;

/* Puts the number of gourds given to the statue (State +0x44D0) into parameter @3 of the name, then returns the
 * ObjectDef entry. */
void CInteractableEgyptStatue_GetDefinition(CInteractableEgyptStatue *self) {
    Text_SetThirdNumber(gState->unk_44D0);
    ObjectDef_GetObject(self->actor->id);
}

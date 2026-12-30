/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Text_SetThirdNumber(u8);
M2C_UNK ObjectDef_GetObject(u16);
extern GameState *gState;

/* Puts the number of brochures left (State +0x44C5) into parameter @3 of the name, then returns the ObjectDef
 * entry. */
void CInteractableBrochureRack_GetDefinition(CInteractableBrochureRack *self) {
    Text_SetThirdNumber(gState->unk_44C5);
    ObjectDef_GetObject(self->actor->id);
}

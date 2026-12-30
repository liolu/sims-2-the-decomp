/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK CActorCharacter_InitBehaviour(s32);

/* Calls CActorCharacter_InitBehaviour again to recreate the controllers and interaction of the actor, then
 * finishes; used for stuck NPCs. */
void CRebootAIController_Update(CRebootAIController *self) {
    CActorCharacter_InitBehaviour((s32) self->actor);
    self->finished = 1;
}

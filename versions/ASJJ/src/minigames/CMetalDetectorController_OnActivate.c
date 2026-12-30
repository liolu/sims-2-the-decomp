/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Actor_PlayAnim(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);

/* On activation, plays animation 0x48 where the player takes out the metal detector. */
void CMetalDetectorController_OnActivate(CMetalDetectorController *self) {
    Actor_PlayAnim((s32) self->actor, 0x48, 0, 1, 0);
}

/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Actor_PlayAnim(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);

/* On activation, puts the player in the water gun idle pose (looping animation 0x44). */
void CWatergunController_OnActivate(CWatergunController *self) {
    Actor_PlayAnim((s32) self->actor, 0x44, 1, 1, 0);
}

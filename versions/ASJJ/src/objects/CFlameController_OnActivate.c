/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Actor_PlayAnim(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);

/* On activation, starts flame animation 0 and secondary animation 0xC8 in a loop. */
void CFlameController_OnActivate(CFlameController *self) {
    Actor_PlayAnim((s32) self->actor, 0, 1, 1, 0);
    Actor_PlayAnim((s32) self->actor, 0xC8, 1, 1, 0);
}

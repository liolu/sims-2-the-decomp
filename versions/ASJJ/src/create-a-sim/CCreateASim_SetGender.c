/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Actor_PlayAnim(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32);

/* Selects gender gender (0 female, 1 male) at +0x76: hides the old Sim, shows the other one and resets the idle
 * animation. */
void CCreateASim_SetGender(CCreateASim *self, u16 gender) {
    u16 oldGender;
    CActorHero *newSim;
    CActorHero *oldSim;

    oldGender = self->gender;
    if (oldGender == gender) {
        return;
    }
    oldSim        = M2C_FIELD(((u8 *) self + (oldGender * 4)), void **, 0x48);
    oldSim->flags = (s32) (oldSim->flags & ~1);
    Actor_PlayAnim(M2C_FIELD(((u8 *) self + (self->gender * 4)), s32 *, 0x48), 0, 1, 1, 0);
    self->gender          = gender;
    newSim                = M2C_FIELD(((u8 *) self + (self->gender * 4)), void **, 0x48);
    newSim->flags         = (s32) (newSim->flags | 1);
    self->idleAnim        = 0;
    self->idleFrames      = 0;
    self->idleAnimPlaying = 0;
}

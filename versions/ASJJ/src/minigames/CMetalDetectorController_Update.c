/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Actor_PlayAnim(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
M2C_UNK Player_MoveTankStyle(void *, M2C_UNK);
extern void *gPad;

/* Moves the player without running and plays walk 0x46 (backwards with Down) or idle 0x47 of the metal detector;
 * still if +0x34. */
void CMetalDetectorController_Update(CMetalDetectorController *self) {
    u16 held;
    CActor *actor;
    volatile s32 scratch[3];

    if (self->locked == 0) {
        Player_MoveTankStyle(self->actor, 0);
        held = *(u16 *) ((u8 *) gPad + 2);
        if (held & 0xF0) {
            Actor_PlayAnim(self->actor, 0x46, 1, 0, (held & 0x80) != 0);
            return;
        }
        actor = self->actor;
        if ((actor->anim != 0x46) && (((u32) (actor->unk_1F8 << 0x1F) >> 0x1F) != 1)) {
            return;
        }
        Actor_PlayAnim(actor, 0x47, 1, 1, 0);
        return;
    }
    scratch[0]              = 0;
    scratch[1]              = 0;
    self->actor->velocity.y = 0;
}

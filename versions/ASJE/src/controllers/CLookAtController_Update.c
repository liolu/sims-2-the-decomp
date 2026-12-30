/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

M2C_UNK Actor_FaceActor(s32, s32, M2C_UNK);

/* Every frame turns the actor toward target +0x28. Never ends by itself and does nothing without a target. */
void CLookAtController_Update(CLookAtController *self) {
    s32 target;

    target = self->unk_28;
    if (target == 0) {
        return;
    }
    Actor_FaceActor((s32) self->actor, target, 0);
}

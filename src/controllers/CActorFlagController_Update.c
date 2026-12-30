/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
#include "m2c.h"

/* Sets or clears mask +0x2C in the flags (+4) of the target actor according to +0x30, then finishes at once. */
void CActorFlagController_Update(CActorFlagController *self) {
    CActor *target;

    target = self->targetActor;
    if (target == NULL) {
        target = self->actor;
    }
    if (self->setMode != 0) {
        target->flags = (s32) (target->flags | self->flagMask);
    } else {
        target->flags = (s32) (target->flags & ~self->flagMask);
    }
    self->finished = 1;
}

/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

/* Prepares the scale change: counter to zero, duration, default actor, and remembers the state of its interaction
 * in +0x54. */
void CScaleController_OnActivate(CScaleController *self) {
    u8 *q;
    s32 wasEnabled;
    self->frame      = 0;
    self->frameCount = self->duration;
    if (self->targetActor == 0) {
        self->targetActor = (s32) self->actor;
    }
    wasEnabled = 0;
    q          = *(u8 **) ((u8 *) self->targetActor + 304);
    if (q != 0) {
        if (*(u8 *) (q + 28) != 0) {
            wasEnabled = 1;
        }
    }
    self->wasEnabled = wasEnabled;
}

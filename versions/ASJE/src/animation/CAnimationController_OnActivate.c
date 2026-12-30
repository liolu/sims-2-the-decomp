#include "classes.h"
#include "m2c.h"

/* Resets the step (+0x14) to 0 so the animation restarts when the controller regains control. */
void CAnimationController_OnActivate(CAnimationController *self) {
    self->step = 0;
}

/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void IActorStylusSlider_Update(void *arg0);

/* Updates the depth slider only every other frame, using the byte at +0xA9 which toggles between 0 and 1. */
void CSliderDepth_Update(CSliderDepth *self) {
    if (self->frameToggle != 0) {
        IActorStylusSlider_Update(self);
    }
    self->frameToggle = self->frameToggle == 0;
}

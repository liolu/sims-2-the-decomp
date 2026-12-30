/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void Sound_Stop(s32 arg0);

/* End of a depth slider drag: stops the sound whose id is at +0xAC. */
void CSliderDepth_OnTouchEnd(CSliderDepth *self) {
    if (self->loopSoundId != -1) {
        Sound_Stop(self->loopSoundId);
    }
}

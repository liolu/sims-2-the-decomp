/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 CSliderDepth_vtable[];
void Sound_Stop(s32 arg0);
void IActorStylusSlider_BaseDtor(void *arg0);

/* Complete destructor of the depth slider: stops the looping sound kept at +0xAC, then calls the
 * IActorStylusSlider destructor. */
u8 *CSliderDepth_Dtor(CSliderDepth *self) {
    self->vtable = CSliderDepth_vtable;
    if (self->loopSoundId != -1) {
        Sound_Stop(self->loopSoundId);
        self->loopSoundId = -1;
    }
    IActorStylusSlider_BaseDtor(self);
    return ((u8 *) self);
}

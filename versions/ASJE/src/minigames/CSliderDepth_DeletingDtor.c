/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern u8 CSliderDepth_vtable[];
void Sound_Stop(s32 arg0);
void IActorStylusSlider_BaseDtor(void *arg0);
void Mem_Delete(void *arg0);

/* Deleting destructor of the depth slider: stops its sound, calls the base destructor and frees the memory. */
u8 *CSliderDepth_DeletingDtor(CSliderDepth *self) {
    self->vtable = CSliderDepth_vtable;
    if (self->loopSoundId != -1) {
        Sound_Stop(self->loopSoundId);
        self->loopSoundId = -1;
    }
    IActorStylusSlider_BaseDtor(self);
    Mem_Delete(self);
    return ((u8 *) self);
}

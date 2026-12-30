/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

/* Destroys the sound effects volume slider (+0xC) and hides the title of the options page. */
void COptionPageSFX_Close(COptionPageSFX *self) {
    void **slider;
    void *title;

    slider = (void **) self->volumeSlider;
    if (slider != NULL) {
        M2C_FIELD(*slider, M2C_UNK(**)(), 4)(slider);
    }
    title                      = self->titleActor;
    M2C_FIELD(title, s32 *, 4) = (s32) (M2C_FIELD(title, s32 *, 4) & ~1);
}

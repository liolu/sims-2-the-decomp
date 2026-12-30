/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK IActorStylusSlider_BaseDtor(void *);
extern M2C_UNK GPMenu_CSoundSlider_vtable;

/* Destroys a volume slider and its handle sprite (+0xB0), without freeing the object. */
void *GPMenu_CSoundSlider_Dtor(GPMenu_CSoundSlider *self) {
    void **temp_r0;

    self->vtable = &GPMenu_CSoundSlider_vtable;
    temp_r0      = (void **) self->handleSprite;
    if (temp_r0 != NULL) {
        M2C_FIELD(*temp_r0, M2C_UNK(**)(), 4)(temp_r0);
    }
    IActorStylusSlider_BaseDtor(self);
    return self;
}

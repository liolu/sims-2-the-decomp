#include "classes.h"
#include "m2c.h"

/* Default open of an options page: makes visible the title text actor kept at +8. */
void IOptionPage_Open(IOptionPage *self) {
    void *temp_r1;

    temp_r1                      = self->titleActor;
    M2C_FIELD(temp_r1, s32 *, 4) = (s32) (M2C_FIELD(temp_r1, s32 *, 4) | 1);
}

#include "classes.h"
#include "m2c.h"

/* Default close of an options page: hides the title text actor (+8) by clearing its visible bit. */
void IOptionPage_Close(IOptionPage *self) {
    void *temp_r1;

    temp_r1                      = self->titleActor;
    M2C_FIELD(temp_r1, s32 *, 4) = (s32) (M2C_FIELD(temp_r1, s32 *, 4) & ~1);
}

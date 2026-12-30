#include "classes.h"
#include "m2c.h"

/* Returns the index of the button's idle image in the gActionButtonImages table: button number (+0xA) x 2 + 2. */
s32 GPMenu_CActionButton_GetImageIndex(GPMenu_CActionButton *self) {
    return (self->id * 2) + 2;
}

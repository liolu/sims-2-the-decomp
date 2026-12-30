#include "m2c.h"

/* Returns the address of the parameters (+0x18) of a paintable picture controller (type 0xF). */
s32 CArtGalleryPaintingController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}

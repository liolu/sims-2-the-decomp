#include "m2c.h"

/* Sets at +0x18 the gap between the chosen depth and the object's depth (0 to 0x80); the larger it is, the more
 * the picture is distorted. */
void MetalDetector_SetDepthGap(void *display, s32 gap) {
    M2C_FIELD(display, s32 *, 0x18) = gap;
}

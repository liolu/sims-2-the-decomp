#include "m2c.h"

/* Returns 1 if layer layer is an extended affine layer in video mode videoMode (modes 3, 4 and 5). */
s32 Bg_IsExtendedLayer(s32 videoMode, s32 layer) {
    if ((videoMode == 3 && layer >= 3) || (videoMode == 4 && layer >= 3) || (videoMode == 5 && layer >= 2)) {
        return 1;
    }
    return 0;
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Returns 1 if layer layer is a plain affine layer in video mode videoMode (modes 1, 2 and 4). */
s32 Bg_IsAffineLayer(s32 videoMode, s32 layer) {
    if ((videoMode == 1 && layer >= 3) || (videoMode == 2 && layer >= 2) || (videoMode == 4 && layer == 2)) {
        return 1;
    }
    return 0;
}

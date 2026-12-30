#include "m2c.h"

/* Default texture VRAM free function (pointer data_0213892c): no manager is installed, it always returns the error
 * -1. */
s32 FreeTexVram_(void) {
    return -1;
}

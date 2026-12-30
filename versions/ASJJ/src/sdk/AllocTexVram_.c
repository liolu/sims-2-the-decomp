#include "m2c.h"

/* Default texture VRAM allocation function (pointer gAllocTexVramFunc): no manager is installed, it always returns
 * the error key 0. */
s32 AllocTexVram_(void) {
    return 0;
}

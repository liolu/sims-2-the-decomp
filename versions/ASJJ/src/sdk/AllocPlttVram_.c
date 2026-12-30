#include "m2c.h"

/* Default palette VRAM allocation function (pointer gAllocPlttVramFunc): no manager is installed, it always
 * returns the error key 0. */
s32 AllocPlttVram_(void) {
    return 0;
}

#include "m2c.h"

/* Default palette VRAM free function (pointer gFreePlttVramFunc): no manager is installed, it always returns the
 * error -1. */
s32 FreePlttVram_(void) {
    return -1;
}

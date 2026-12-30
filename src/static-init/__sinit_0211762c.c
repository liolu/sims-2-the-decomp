#include "globals.h"
#include "m2c.h"

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: sets data_02142eb0 to 0x400. */
__declspec(INIT) void __sinit_0211762c(void) {
    data_02142eb0 = 0x400;
}

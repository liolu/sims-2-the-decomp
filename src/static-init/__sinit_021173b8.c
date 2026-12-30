#include "globals.h"
#include "m2c.h"

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: sets data_0213e6f4 to 0x100000. */
__declspec(INIT) void __sinit_021173b8(void) {
    data_0213e6f4 = 0x100000;
}

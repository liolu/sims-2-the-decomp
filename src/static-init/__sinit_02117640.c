/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: sets data_02142eb4, data_02142eb8 and data_02142ebc to 0xB33, 0x3000 and 0x1000. */
__declspec(INIT) void __sinit_02117640(void) {
    data_02142eb8 = 0x3000;
    data_02142eb4 = 0xB33;
    data_02142ebc = 0x1000;
}

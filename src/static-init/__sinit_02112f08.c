/* compiler: 1.2/sp2p3 */
#include "globals.h"
#include "m2c.h"

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: sets three fixed point values: data_0213e560 and data_0213e564 to 0x66, data_0213e568 to
 * -0x66. */
__declspec(INIT) void __sinit_02112f08(void) {
    data_0213e564 = 0x66;
    data_0213e568 = -0x66;
    data_0213e560 = 0x66;
}

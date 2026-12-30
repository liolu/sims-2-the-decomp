/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern s32 data_ov009_0214c220;

#pragma define_section INIT ".init" \
                            ".init"

/* Overlay static initialiser of the detector: sets the scale data_ov009_0214c220 to 0x8000, x8 between the world
 * and the displayed map. */
__declspec(INIT) void __sinit_ov009_0214c0d4(void) {
    data_ov009_0214c220 = 0x8000;
}

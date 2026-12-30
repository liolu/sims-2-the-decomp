/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Turns a Bink sound track on or off: stores onOff at +0x64 and returns it; at 0 the output is filled with
 * silence. */
s32 BinkSound_SetOnOff(void *track, s32 onOff) {
    M2C_FIELD(track, s32 *, 0x64) = onOff;
    return M2C_FIELD(track, s32 *, 0x64);
}

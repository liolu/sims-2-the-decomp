/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

/* Stores the pause state (paused) of a Bink sound track at +0x84 and returns it; the track plays silence while it
 * is 1. */
s32 BinkSound_Pause(void *track, s32 paused) {
    M2C_FIELD(track, s32 *, 0x84) = paused;
    return M2C_FIELD(track, s32 *, 0x84);
}

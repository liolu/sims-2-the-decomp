/* compiler: 1.2/sp3 */
#include "m2c.h"

M2C_UNK BinkSound_StartChannels();

/* Called by Bink to ask whether the track accepts sound: starts the channels on the first call, then always
 * returns 0. */
s32 BinkSound_Ready(void *track) {
    if (M2C_FIELD(track, s32 *, 0xA8) == 0) {
        M2C_FIELD(track, s32 *, 0xA8) = 1;
        BinkSound_StartChannels();
    }
    return 0;
}

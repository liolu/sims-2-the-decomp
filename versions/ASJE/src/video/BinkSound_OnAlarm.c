/* compiler: 1.2/sp3 */
#include "m2c.h"

/* Refill alarm of a Bink sound track: calls the mono or stereo fill function stored at +0xAC of the track. */
void BinkSound_OnAlarm(void *track) {
    M2C_FIELD(track, M2C_UNK(**)(void *), 0xAC)(track);
}

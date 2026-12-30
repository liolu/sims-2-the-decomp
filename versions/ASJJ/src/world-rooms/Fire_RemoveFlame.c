/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Removes a flame from the counter of the current room of fires (State+0x4628), when the player puts one out. */
void Fire_RemoveFlame(s32 *fires) {
    u8 *flames = (u8 *) fires + 4 + *fires;
    if (*flames != 0) {
        *flames = *flames - 1;
    }
}

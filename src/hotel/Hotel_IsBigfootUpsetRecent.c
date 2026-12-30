/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

extern GameState *gState;

/* Returns 1 if less than 24 hours have passed since the date at +0x2DC; only used for character 5 (Bigfoot) and
 * their mood. */
s32 Hotel_IsBigfootUpsetRecent(HotelData *hotel) {
    if (gState->now < (s32) (hotel->bigfootUpsetTime + 0x15180)) {
        return 1;
    }
    return 0;
}

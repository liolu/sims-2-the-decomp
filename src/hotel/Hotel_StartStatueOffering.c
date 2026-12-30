/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

extern GameState *gState;

/* After an offering to the statue, sets the +0x2D4 deadline to one week (0x93A80 seconds) if the previous one has
 * passed. */
void Hotel_StartStatueOffering(HotelData *hotel) {
    s32 now;

    now = gState->now;
    if (hotel->statueOfferingEnd <= now) {
        hotel->statueOfferingEnd = now + 0x93A80;
    }
}

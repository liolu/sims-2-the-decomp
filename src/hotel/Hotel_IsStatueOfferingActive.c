#include "game.h"
#include "m2c.h"

extern GameState *gState;

/* Returns 1 while the offerings to the Egyptian statue are still running: the +0x2D4 deadline has not passed the
 * time at State+0x480C. */
s32 Hotel_IsStatueOfferingActive(HotelData *hotel) {
    if (hotel->statueOfferingEnd >= gState->now) {
        return 1;
    }
    return 0;
}

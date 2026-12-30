/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern GameState *gState;

/* Catches up the time spent with the console off, up to endTime: consumes the fuel rods (+0x2C8) and the statue
 * offerings (5 per week, +0x2D0). */
void Hotel_CatchUpTimers(HotelData *hotel, s32 dummy, volatile s32 endTime) {
    s32 limit;
    s32 *barsPtr;
    s32 *endPtr;

    barsPtr = (s32 *) &hotel->fuelBars;
    endPtr  = (s32 *) &hotel->furnaceEnd;
    limit   = endTime;
    while (hotel->fuelBars != 0 && hotel->furnaceEnd < limit) {
        *barsPtr = *barsPtr - 1;
        *endPtr  = *endPtr + ((gState->mechanical * 0x1C20) + 0x3F480);
    }
    while (hotel->statueOfferings > 0 && hotel->statueOfferingEnd < limit) {
        hotel->statueOfferingEnd = hotel->statueOfferingEnd + 0x93A80;
        hotel->statueOfferings   = hotel->statueOfferings - 5;
    }
}

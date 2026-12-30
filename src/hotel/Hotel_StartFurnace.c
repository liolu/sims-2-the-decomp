/* compiler: 1.2/sp2p3  */
#include "game.h"
#include "m2c.h"

extern GameState *gState;

/* After a fuel rod is added, sets the burn end +0x2CC to 3 days plus 2 hours per mechanical point and sets bit 4
 * of State. */
void Hotel_StartFurnace(HotelData *hotel) {
    s32 now;

    now = gState->now;
    if (hotel->furnaceEnd <= now) {
        hotel->furnaceEnd = now + ((gState->mechanical * 0x1C20) + 0x3F480);
    }
    gState->flags = (s32) gState->flags | 0x10;
}

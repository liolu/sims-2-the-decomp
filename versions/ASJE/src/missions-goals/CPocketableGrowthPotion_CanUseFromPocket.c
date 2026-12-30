#include "game.h"
#include "m2c.h"

extern GameWorld *gWorld;

/* The growth potion can only be used in room 0x13, the "Sun Deck" terrace. */
s32 CPocketableGrowthPotion_CanUseFromPocket(void) {
    if (gWorld->roomId == 0x13) {
        return 1;
    }
    return 0;
}

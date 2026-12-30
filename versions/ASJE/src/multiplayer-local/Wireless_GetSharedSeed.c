#include "m2c.h"

extern u16 gWirelessSharedSeed;

/* Returns the random seed shared by the consoles (u16 gWirelessSharedSeed), used to shuffle the cards the same way
 * on both sides. */
u16 Wireless_GetSharedSeed(void) {
    return gWirelessSharedSeed;
}

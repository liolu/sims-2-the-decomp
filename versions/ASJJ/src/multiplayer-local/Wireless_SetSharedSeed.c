#include "m2c.h"

extern s16 gWirelessSharedSeed;

/* Stores the random seed shared by the consoles (u16 gWirelessSharedSeed); the card game adds 1 on each new deal. */
void Wireless_SetSharedSeed(s16 seed) {
    gWirelessSharedSeed = seed;
}

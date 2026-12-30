#include "m2c.h"

/* Clears the 30 dirt piles of list piles (the "present" byte of each pair) when entering a room, if bit 0x100 of
 * State asks for the hotel to be restored. */
void Ick_ClearAll(u8 *piles) {
    u8 i = 0;
    do {
        *(s8 *) (piles + i * 2 + 1) = 0;
        i += 1;
    } while ((u32) i < 0x1E);
}

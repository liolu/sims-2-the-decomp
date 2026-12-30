#include "m2c.h"

/* Empties the list of 30 dirt piles for a new game. */
void Ick_Init(u8 *piles) {
    u8 i = 0;
    do {
        *(s8 *) (piles + i * 2 + 1) = 0;
        i += 1;
    } while ((u32) i < 0x1E);
}

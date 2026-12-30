#include "m2c.h"

/* Zeroes the dust piles of the 33 rooms (bytes +8); used after the maid has come. */
void Dust_ClearAllRooms(s32 dust) {
    u8 i = 0;
    do {
        *(s8 *) (dust + i + 8) = 0;
        i++;
    } while (i < 0x21);
}

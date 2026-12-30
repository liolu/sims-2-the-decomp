/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Empties the treasure map: object count to zero and 32x24 grid (+0x70C) filled with 0xFF, the value of an empty
 * cell. */
void Treasure_Clear(u8 *map) {
    s32 i;
    s32 j;

    *(s32 *) map = 0;
    for (i = 0; i < 24; i++) {
        for (j = 0; j < 32; j++) {
            map[i * 32 + j + 0x70C] = 0xFF;
        }
    }
}

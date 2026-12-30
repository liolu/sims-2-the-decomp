/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Fire_AddFlame(M2C_UNK, s32);

/* Adds a flame to room room if it can burn: 18, 15, 8, 29, 20 (bedrooms), 10 (freezer) or 6 (town hall); fires =
 * State+0x4620. */
void Fire_AddToRoom(M2C_UNK fires, s32 room) {
    s32 slot;

    slot = -1;
    switch (room) {                                 /* irregular */
        case 20:
            slot = 4;
            break;
        case 29:
            slot = 3;
            break;
        case 18:
            slot = 0;
            break;
        case 15:
            slot = 1;
            break;
        case 8:
            slot = 2;
            break;
        case 10:
            slot = 5;
            break;
        case 6:
            slot = 6;
            break;
    }
    if (slot == -1) {
        return;
    }
    Fire_AddFlame(fires, slot);
}

#include "m2c.h"

/* Gives the NPC tied to mission *goals: 0 and others = 5 (Bigfoot), 1 = 6 (Frankie Fusilli), 2 = 4 (Ava Cadavra),
 * 3 and 4 = 14 (Optimum Alfred); used by the penthouse occupancy message. */
s32 Goal_GetPenthouseOccupantNpc(u8 *goals) {
    u8 temp_r0;
    temp_r0 = *goals;
    switch (temp_r0) {
        case 0:
            return 5;
        case 1:
            return 6;
        case 2:
            return 4;
        case 3:
            return 0xE;
        case 4:
            return 0xE;
        default:
            return 5;
    }
}

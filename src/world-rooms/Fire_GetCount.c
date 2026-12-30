/* compiler: 1.2/sp2p3  */
#include "m2c.h"

/* Returns the number of flames of room room, or 0 if it cannot burn; fires = State+0x4620. */
u8 Fire_GetCount(s32 fires, s32 room) {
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
    if (slot != -1) {
        return M2C_FIELD((fires + slot), u8 *, 4);
    }
    return 0U;
}

/* compiler: 1.2/sp2p3  */
#include "m2c.h"

/* Returns the base price by room type: 0x1D 400, 0x0F 600, 0x12 700, 8 800, 0x14 (penthouse) 1000, otherwise 0. */
s32 Room_GetBasePrice(s32 roomType) {
    s32 price;

    price = 0;
    switch (roomType) {                                 /* irregular */
        case 20:
            price = 0x3E8;
            break;
        case 8:
            price = 0x320;
            break;
        case 29:
            price = 0x190;
            break;
        case 15:
            price = 0x258;
            break;
        case 18:
            price = 0x2BC;
            break;
    }
    return price;
}

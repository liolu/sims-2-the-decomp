#include "m2c.h"

M2C_UNK GuestEvent_SwapFurniture();

/* Call from a sad guest (text 0x88D): swaps the furniture of their room; only calls GuestEvent_SwapFurniture. */
void GuestEvent_SwapRoomFurnitureSad(void) {
    GuestEvent_SwapFurniture();
}

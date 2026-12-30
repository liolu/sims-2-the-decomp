#include "m2c.h"

M2C_UNK GuestEvent_SwapFurniture();

/* Call from an angry guest (text 0x8AB): swaps the furniture of their room; only calls GuestEvent_SwapFurniture. */
void GuestEvent_SwapRoomFurnitureAngry(void) {
    GuestEvent_SwapFurniture();
}

#include "m2c.h"

M2C_UNK GuestEvent_SwapFurniture();

/* Call from a loopy guest (text 0x8C9): swaps the furniture of their room; only calls GuestEvent_SwapFurniture. */
void GuestEvent_SwapRoomFurnitureLoopy(void) {
    GuestEvent_SwapFurniture();
}

#include "m2c.h"

M2C_UNK GuestEvent_SwapFurniture();

/* Call from a flirty guest (text 0x8EB): swaps the furniture of their room; only calls GuestEvent_SwapFurniture. */
void GuestEvent_SwapRoomFurnitureFlirty(void) {
    GuestEvent_SwapFurniture();
}

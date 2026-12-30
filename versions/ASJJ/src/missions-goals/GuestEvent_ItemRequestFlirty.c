#include "m2c.h"

M2C_UNK GuestEvent_StartItemRequest();

/* Call from a flirty guest (text 0x8EA): asks for an item to be delivered; only calls GuestEvent_StartItemRequest. */
void GuestEvent_ItemRequestFlirty(void) {
    GuestEvent_StartItemRequest();
}

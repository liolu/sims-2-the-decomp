#include "m2c.h"

M2C_UNK GuestEvent_StartItemRequest();

/* Call from a loopy guest (text 0x8C8): asks for an item to be delivered; only calls GuestEvent_StartItemRequest. */
void GuestEvent_ItemRequestLoopy(void) {
    GuestEvent_StartItemRequest();
}

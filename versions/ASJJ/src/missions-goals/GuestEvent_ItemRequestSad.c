#include "m2c.h"

M2C_UNK GuestEvent_StartItemRequest();

/* Call from a sad guest (text 0x88C): asks for an item to be delivered; only calls GuestEvent_StartItemRequest. */
void GuestEvent_ItemRequestSad(void) {
    GuestEvent_StartItemRequest();
}

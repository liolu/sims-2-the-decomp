#include "m2c.h"

M2C_UNK GuestEvent_StartItemRequest();

/* Call from an angry guest (text 0x8AA): asks for an item to be delivered; only calls GuestEvent_StartItemRequest. */
void GuestEvent_ItemRequestAngry(void) {
    GuestEvent_StartItemRequest();
}

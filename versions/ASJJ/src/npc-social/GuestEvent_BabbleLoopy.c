#include "m2c.h"

/* Call with no consequence from a deranged guest (text 0x8B2): it talks nonsense; the function is empty. */
void GuestEvent_BabbleLoopy(void) {}

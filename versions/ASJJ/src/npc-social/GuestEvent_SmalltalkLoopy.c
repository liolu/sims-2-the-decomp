#include "m2c.h"

/* Call with no consequence from a deranged guest (text 0x8C6): small talk or wrong number; the function is empty. */
void GuestEvent_SmalltalkLoopy(void) {}

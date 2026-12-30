#include "m2c.h"

/* Call from a deranged guest (text 0x905): hotel score too low; the function is empty, the call has no
 * consequence. */
void GuestEvent_LowScoreLoopy(void) {}

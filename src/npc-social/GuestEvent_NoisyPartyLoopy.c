#include "m2c.h"

/* Call from a deranged guest (text 0x8F4): noisy party at another guest; the function is empty, the call has no
 * consequence. */
void GuestEvent_NoisyPartyLoopy(void) {}

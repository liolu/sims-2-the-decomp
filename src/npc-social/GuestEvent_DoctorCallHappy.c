#include "m2c.h"

/* Call with no consequence from a happy guest (text 0x857): small talk: thinks it is calling a doctor; the
 * function is empty. */
void GuestEvent_DoctorCallHappy(void) {}

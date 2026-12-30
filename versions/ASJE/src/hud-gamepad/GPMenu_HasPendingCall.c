#include "m2c.h"

/* Returns byte +0x18E of the phone (State+0x31BE): non-zero when a call is waiting; touching the button then opens
 * the conversation. */
u8 GPMenu_HasPendingCall(void *self) {
    return M2C_FIELD(self, u8 *, 0x18E);
}

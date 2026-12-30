#include "m2c.h"

M2C_UNK RtcSendPxiCommand(M2C_UNK);

/* Library function: asks the ARM7 for the raw date and time. */
void RTCi_ReadRawDateTimeAsync(void) {
    RtcSendPxiCommand(0x10);
}

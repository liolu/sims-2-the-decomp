#include "m2c.h"

M2C_UNK RtcSendPxiCommand(M2C_UNK);

/* Library function: asks the ARM7 for the raw time. */
void RTCi_ReadRawTimeAsync(void) {
    RtcSendPxiCommand(0x12);
}

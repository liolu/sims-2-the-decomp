#include "m2c.h"

M2C_UNK RtcSendPxiCommand(M2C_UNK);

/* Library function: asks the ARM7 to write status register 2 of the clock. */
void RTCi_WriteRawStatus2Async(void) {
    RtcSendPxiCommand(0x27);
}

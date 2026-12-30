/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK PushCommand_impl(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);

/* Sound library: queues command 0x11 to set up a sound capture unit, packing its options into flag bits 27 to 31. */
void SND_SetupCapture(s32 captureNo, s32 format, M2C_UNK buffer, M2C_UNK length, s32 loop, s32 input, s32 output) {
    PushCommand_impl(0x11, buffer, length,
                     (captureNo << 0x1F) | (format << 0x1E) | (loop << 0x1D) | (input << 0x1C) | (output << 0x1B), 0);
}

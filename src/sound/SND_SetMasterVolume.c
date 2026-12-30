/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK PushCommand_impl(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);

/* Sound library: queues command 0x17 to set the master volume. */
void SND_SetMasterVolume(M2C_UNK volume) {
    PushCommand_impl(0x17, volume, 0, 0, 0);
}

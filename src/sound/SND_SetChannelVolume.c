/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK PushCommand_impl(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);

/* Sound library: queues command 0x14 to set the volume of the channels of mask channelMask. */
void SND_SetChannelVolume(M2C_UNK channelMask, M2C_UNK volume, M2C_UNK volumeShift) {
    PushCommand_impl(0x14, channelMask, volume, volumeShift, 0);
}

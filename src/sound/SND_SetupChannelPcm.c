/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK PushCommand_impl(M2C_UNK, s32, M2C_UNK, s32, s32);

/* Sound library: queues command 0x0E to set up a PCM channel (data, format, loop, volume, timer and pan). */
void SND_SetupChannelPcm(s32 channelNo, s32 format, M2C_UNK data, s32 loopMode, s32 loopStart, s32 dataLength, s32 volume,
                         s32 volumeShift, s32 timer, s32 pan) {
    PushCommand_impl(0xE, channelNo | (timer << 0x10), data, dataLength | ((volume << 0x18) | (volumeShift << 0x16)),
                     loopStart | ((loopMode << 0x1A) | (format << 0x18) | (pan << 0x10)));
}

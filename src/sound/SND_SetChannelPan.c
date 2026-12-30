/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void PushCommand_impl(s32, s32, s32, s32, s32);

/* Sound library: queues command 0x15 to set the pan of the channels of mask channelMask. */
void SND_SetChannelPan(s32 channelMask, s32 pan) {
    PushCommand_impl(0x15, channelMask, pan, 0, 0);
}

/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void PushCommand_impl(s32, s32, s32, s32, s32);

/* Sound library: queues command 0x13 to set the timer (pitch) of the channels of mask channelMask. */
void SND_SetChannelTimer(s32 channelMask, s32 timer) {
    PushCommand_impl(0x13, channelMask, timer, 0, 0);
}

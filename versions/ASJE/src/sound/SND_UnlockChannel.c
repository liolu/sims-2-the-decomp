/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void PushCommand_impl(s32, s32, s32, s32, s32);

/* Sound library: queues command 0x1B to unlock the channels of mask channelMask. */
void SND_UnlockChannel(s32 channelMask, s32 flags) {
    PushCommand_impl(0x1B, channelMask, flags, 0, 0);
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void PushCommand_impl(s32, s32, s32, s32, s32);

/* Sound library: queues command 0x0C to start channels, captures and alarms together. */
void SND_StartTimer(s32 channelMask, s32 captureMask, s32 alarmMask, s32 flags) {
    PushCommand_impl(0xC, channelMask, captureMask, alarmMask, flags);
}

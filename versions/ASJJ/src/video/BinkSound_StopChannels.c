#include "m2c.h"

M2C_UNK SND_StopTimer(s32, M2C_UNK, s32, M2C_UNK);
s32 SND_GetCurrentCommandTag();
M2C_UNK SND_WaitForCommandProc(s32);
M2C_UNK SND_FlushCommand(M2C_UNK);

/* Stops the channels and alarm of a Bink sound track and waits until the ARM7 has processed the command. */
void BinkSound_StopChannels(void *track) {
    s32 currentCommandTag;
    s32 channelMask;

    channelMask = 1 << M2C_FIELD(track, s32 *, 0x88);
    if (M2C_FIELD(track, s32 *, 0x78) == 2) {
        channelMask |= 1 << M2C_FIELD(track, s32 *, 0x8C);
    }
    SND_StopTimer(channelMask, 0, 1 << M2C_FIELD(track, s32 *, 0x90), 0);
    currentCommandTag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(currentCommandTag);
}

#include "m2c.h"

typedef struct Func020DB788Obj {
    u8 unk_00[0x78];
    s32 unk_78;
    u8 unk_7C[0xC];
    s32 unk_88;
    s32 unk_8C;
    s32 unk_90;
} Func020DB788Obj;

M2C_UNK SND_StopTimer(s32, M2C_UNK, s32, M2C_UNK);
s32 SND_GetCurrentCommandTag();
M2C_UNK SND_WaitForCommandProc(s32);
M2C_UNK SND_FlushCommand(M2C_UNK);

/* Stops the channels and alarm of a Bink sound track and waits until the ARM7 has processed the command. */
void BinkSound_StopChannels(void *track) {
    Func020DB788Obj *obj = track;
    s32 currentCommandTag;
    s32 channelMask;

    channelMask = 1 << obj->unk_88;
    if (obj->unk_78 == 2) {
        channelMask |= 1 << obj->unk_8C;
    }
    SND_StopTimer(channelMask, 0, 1 << obj->unk_90, 0);
    currentCommandTag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(currentCommandTag);
}

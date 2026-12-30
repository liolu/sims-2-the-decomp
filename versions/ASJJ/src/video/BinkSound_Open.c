/* compiler: 1.2/sp3 */
#include "m2c.h"

s32 BinkSound_SetupChannels(void *);
s32 BinkSound_AllocChannels(void *);
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);
extern M2C_UNK BinkSound_Close;
extern M2C_UNK BinkSound_Pause;
extern M2C_UNK BinkSound_SetOnOff;
extern M2C_UNK BinkSound_SetPan;
extern M2C_UNK BinkSound_SetVolume;
extern M2C_UNK BinkSound_Unlock;
extern M2C_UNK BinkSound_Lock;
extern M2C_UNK BinkSound_Ready;

/* Opens a Bink sound track: frequency = frequency, arg2 = bits, channelCount = channel channelCount; sets the
 * function pointers of the 0x17C byte structure. Returns 1 on success. */
s32 BinkSound_Open(void *track, s32 frequency, s32 arg2, s32 channelCount) {
    memset(track, 0, 0x17C);
    M2C_FIELD(track, s32 *, 0x5C)      = 0;
    M2C_FIELD(track, s32 *, 0x60)      = 1;
    M2C_FIELD(track, s32 *, 0x70)      = frequency;
    M2C_FIELD(track, s32 *, 0x74)      = arg2;
    M2C_FIELD(track, s32 *, 0x78)      = channelCount;
    M2C_FIELD(track, s32 *, 0x64)      = 1;
    M2C_FIELD(track, s32 *, 0x84)      = 0;
    M2C_FIELD(track, s32 *, 0x7C)      = 0x7FFF;
    M2C_FIELD(track, s32 *, 0x80)      = 0x8000;
    M2C_FIELD(track, M2C_UNK **, 0)    = &BinkSound_Ready;
    M2C_FIELD(track, M2C_UNK **, 4)    = &BinkSound_Lock;
    M2C_FIELD(track, M2C_UNK **, 8)    = &BinkSound_Unlock;
    M2C_FIELD(track, M2C_UNK **, 0xC)  = &BinkSound_SetVolume;
    M2C_FIELD(track, M2C_UNK **, 0x10) = &BinkSound_SetPan;
    M2C_FIELD(track, M2C_UNK **, 0x14) = &BinkSound_Pause;
    M2C_FIELD(track, M2C_UNK **, 0x18) = &BinkSound_SetOnOff;
    M2C_FIELD(track, M2C_UNK **, 0x1C) = &BinkSound_Close;
    M2C_FIELD(track, s32 *, 0x68)      = 0;
    M2C_FIELD(track, s32 *, 0x88)      = -1;
    M2C_FIELD(track, s32 *, 0x8C)      = -1;
    M2C_FIELD(track, s32 *, 0x90)      = -1;
    if (BinkSound_AllocChannels(track) == 0) {
        return 0;
    }
    if (BinkSound_SetupChannels(track) == 0) {
        return 0;
    }
    M2C_FIELD(track, s32 *, 0xA8) = 0;
    return 1;
}

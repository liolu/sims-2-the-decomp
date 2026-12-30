/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK SoundFilter_ProcessRing(M2C_UNK *, M2C_UNK *, u32);
M2C_UNK DC_FlushRange(s32, M2C_UNK);
extern M2C_UNK gSoundMixer;
extern M2C_UNK data_02142d38;
extern M2C_UNK data_02142d64;
extern M2C_UNK data_02142d94;

/* Periodic capture alarm: filters the ready half of both capture buffers then flushes the cache so they are played
 * again. */
void SoundMixer_OnCaptureAlarm(void) {
    u32 sampleCount;

    sampleCount = (u32) M2C_FIELD(&gSoundMixer, u32 *, 0x580) >> 1;
    if (M2C_FIELD(&gSoundMixer, s32 *, 0x4EC) & 4) {
        sampleCount = sampleCount >> 1;
    }
    SoundFilter_ProcessRing(&data_02142d38, &data_02142d64, sampleCount);
    SoundFilter_ProcessRing(&data_02142d38, &data_02142d94, sampleCount);
    DC_FlushRange(M2C_FIELD(&gSoundMixer, s32 *, 0x57C), 0x2000);
}

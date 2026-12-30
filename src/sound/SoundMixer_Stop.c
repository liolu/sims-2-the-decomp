/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK SND_StopTimer(u16, u8, u8, M2C_UNK);
M2C_UNK SND_WaitForFreeCommand(M2C_UNK);
extern M2C_UNK gSoundMixer;
extern M2C_UNK gSoundDeclick;

/* Stops the channels and timers 2 and 3 of the mixer, then records the stop with bit 4 of gSoundMixer+0xC. */
s32 SoundMixer_Stop(void) {
    s32 stopped;

    stopped = M2C_FIELD(&gSoundMixer, s32 *, 0xC) & 4;
    if (stopped != 0) {
        return stopped;
    }
    SND_WaitForFreeCommand(1);
    SND_StopTimer(M2C_FIELD(&gSoundDeclick, u16 *, 0x58), M2C_FIELD(&gSoundMixer, u8 *, 0x65A),
                  M2C_FIELD(&gSoundMixer, u8 *, 0x65B), 0);
    *(s16 *) 0x0400010A                 = 0;
    *(s16 *) 0x0400010E                 = 0;
    M2C_FIELD(&gSoundMixer, s32 *, 0xC) = (s32) (M2C_FIELD(&gSoundMixer, s32 *, 0xC) | 4);
    return (s32) &gSoundMixer;
}

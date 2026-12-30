/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern M2C_UNK gSoundDeclick;

/* Starts hardware timers 2 and 3 in cascade at the mixer rate; called by the start alarm to count the samples
 * played. */
void SoundMixer_StartTimers(void) {
    *(s16 *) 0x0400010C = 0;
    *(s16 *) 0x0400010E = 0x84;
    *(s16 *) 0x04000108 = 0x10000 - (M2C_FIELD(&gSoundDeclick, u16 *, 0x62) * 8);
    *(s16 *) 0x0400010A = 0x80;
}

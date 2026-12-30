/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK SoundMixer_Start();
extern M2C_UNK gSound;

/* Restarts the mixer output if sound is initialised; called after a long access such as saving. */
void Sound_StartOutput(void) {
    if (M2C_FIELD(&gSound, u8 *, 0) != 1) {
        return;
    }
    M2C_FIELD(&gSound, u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, u8 *, 0xB) | 0x80);
    SoundMixer_Start();
    M2C_FIELD(&gSound, u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, u8 *, 0xB) & ~0xC0);
}

/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void SoundMixer_Mix(void);
void SND_FlushCommand(M2C_UNK);
M2C_UNK SND_RecvCommandReply(M2C_UNK);
void CPi_RestoreContext(void *);
void CP_SaveContext(void *);

extern M2C_UNK gSound;

/* Called by the ITCM frame handler: flushes the sound command queue then runs the mixer, or postpones it (bit
 * 0x40) if a sound function is running. */
void Sound_OnVBlank(void) {
    u8 copContext[32];

    do {

    } while (SND_RecvCommandReply(0) != 0);
    SND_FlushCommand(0);
    if (M2C_FIELD(&gSound, volatile u8 *, 0xB) & 8) {
        return;
    }
    if (M2C_FIELD(&gSound, volatile u8 *, 0xB) & 0x80) {
        M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) | 0x40);
        return;
    }
    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) & ~0x40);
    CP_SaveContext(copContext);
    SoundMixer_Mix();
    CPi_RestoreContext(copContext);
}

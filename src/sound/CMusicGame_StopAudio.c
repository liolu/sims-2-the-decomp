/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK CMusicGame_UnloadSong();
M2C_UNK Music_SelectCallback(M2C_UNK);
extern u8 *gStylus;
extern M2C_UNK gSound;

/* Requests the audio thread to stop and waits for it, unloads the song, then restores the music callback and
 * normal stylus reading. */
void CMusicGame_StopAudio(void *self) {
    M2C_FIELD(self, volatile u8 *, 0xA6D) = 1U;
    do {

    } while (M2C_FIELD(self, volatile u8 *, 0xA6D) != 2);
    CMusicGame_UnloadSong();
    Music_SelectCallback(0);
    *gStylus &= ~0x40;
    M2C_FIELD(&gSound, volatile u8 *, 0xB) = (u8) (M2C_FIELD(&gSound, volatile u8 *, 0xB) & ~8);
}

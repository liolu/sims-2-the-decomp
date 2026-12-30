#include "m2c.h"

M2C_UNK SoundVoice_IsPlaying();

/* Returns 1 if the sound effect with id oid is still playing, else 0; a plain call to the voice test. */
void Sound_IsPlaying(void) {
    SoundVoice_IsPlaying();
}

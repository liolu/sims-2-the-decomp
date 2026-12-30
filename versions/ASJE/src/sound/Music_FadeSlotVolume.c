#include "m2c.h"

extern void *gMusicModule;
extern M2C_UNK gMusicPlayers;

/* Volume fade of player player (0 to 2): startVolume = start (0xFF = unchanged), volume = target (0x80 normal),
 * step = step per tick (0 = immediate). */
void Music_FadeSlotVolume(s32 player, s8 startVolume, s8 volume, s8 step) {
    void *module;

    module = *((M2C_UNK *) ((s8 *) &gMusicPlayers + (player * 4)));
    if (module == NULL) {
        return;
    }
    gMusicModule = module;
    if (step != 0) {
        if (startVolume != 0xFF) {
            M2C_FIELD(module, s8 *, 0x38) = startVolume;
        }
        M2C_FIELD(gMusicModule, s8 *, 0x39) = volume;
        M2C_FIELD(gMusicModule, s8 *, 0x3A) = step;
    } else {
        M2C_FIELD(module, s8 *, 0x38) = volume;
    }
    gMusicModule = NULL;
}

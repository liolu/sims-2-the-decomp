/* compiler: 1.2/sp2p3 -O4,s */
#include "m2c.h"

M2C_UNK Music_StopSlot(s32);
extern void *gMusicModule;
extern M2C_UNK gMusicPool;

/* Walks the three players and frees those that are loaded but stopped (state +0x28 = 0); called every frame by the
 * sound update. */
void Music_FreeFinishedSlots(void) {
    s32 player;
    void *module;

    player = 2;
    do {
        module = M2C_FIELD(((M2C_UNK *) ((s8 *) &gMusicPool + (player * 4))), void **, 8);
        if ((module != NULL) && (M2C_FIELD(module, u8 *, 0x28) == 0)) {
            gMusicModule = module;
            Music_StopSlot(player);
        }
        player -= 1;
    } while (player >= 0);
    gMusicModule = NULL;
}

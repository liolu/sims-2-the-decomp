/* compiler: 1.2/sp2p3 */
#include "m2c.h"
void Music_UpdateTickLength(s32 a, u32 b, void **c, u8 *d);
extern void *gMusicPlayers[];
extern void *gMusicModule;

/* Changes the tempo of player player: bpm in BPM, clamped to 0x20..0xFF, written at +0x2D, then recomputes the
 * tick duration. */
void Music_SetSlotTempo(s32 player, u32 bpm) {
    u8 *module;
    void **modulePtr;
    module = gMusicPlayers[player];
    if (module == NULL) {
        return;
    }
    modulePtr  = &gMusicModule;
    *modulePtr = module;
    if (bpm < 0x20) {
        bpm = 0x20;
    } else if (bpm > 0xFF) {
        bpm = 0xFF;
    }
    module[0x2D] = (u8) bpm;
    Music_UpdateTickLength(player, bpm, modulePtr, module);
}

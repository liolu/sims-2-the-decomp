/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

typedef struct {
    u8 pad[0x24];
    s32 x24;
    s32 x28;
} S;
void RomBin_Unload(s32);
void Mem_DeleteArray(void *);
void Mem_Delete(S *);
void Sound_Stop(s32);
extern GameState *gState;
extern S *gArcadePool;
extern void *data_0213e204;
extern void *data_0213e208;

/* Quits Deluxe Pool (arcade mode 8): saves the record to State+0x46A4, stops the sound, frees memory and tile file
 * 0x9B8. */
void ArcadePool_Leave(void) {
    gState->unk_46A4 = gArcadePool->x24;
    if (gArcadePool->x28 != -1) {
        Sound_Stop(gArcadePool->x28);
        gArcadePool->x28 = -1;
    }
    Mem_Delete(gArcadePool);
    gArcadePool = NULL;
    Mem_DeleteArray(data_0213e204);
    data_0213e204 = 0;
    Mem_DeleteArray(data_0213e208);
    data_0213e208 = 0;
    RomBin_Unload(0x9B8);
}

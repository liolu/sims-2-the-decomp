/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK gOamTileUse;
extern M2C_UNK gOamTilesToFree;
extern s32 gScreen;

/* Makes available the sprite tiles freed during the previous frame on the current screen. */
void Oam_FlushFreedTiles(void) {
    u32 i;
    u32 *a;
    u32 *b;
    a = (u32 *) ((u8 *) &gOamTileUse + (gScreen << 7));
    b = (u32 *) ((u8 *) &gOamTilesToFree + (gScreen << 7));
    for (i = 0; i < 0x20; i++) {
        a[i] = a[i] & b[i];
        b[i] = 0xFFFFFFFF;
    }
}

/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void CActorSprite_AssignPalette(M2C_UNK, M2C_UNK);

/* Reloads the palette of sprite sprite from its palette table (+0x4C). */
void CActorSprite_ReloadPalette(s32 sprite) {
    s32 paletteTable;

    paletteTable = M2C_FIELD(sprite, s32 *, 0x4C);
    if (paletteTable == 0) {
        return;
    }
    CActorSprite_AssignPalette(sprite, paletteTable);
}

/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func0204997CObj {
    u8 unk_00[0x4C];
    s32 unk_4C;
} Func0204997CObj;

void CActorSprite_AssignPalette(M2C_UNK, M2C_UNK);

/* Reloads the palette of sprite sprite from its palette table (+0x4C). */
void CActorSprite_ReloadPalette(s32 sprite) {
    s32 paletteTable;

    paletteTable = ((Func0204997CObj *) sprite)->unk_4C;
    if (paletteTable == 0) {
        return;
    }
    CActorSprite_AssignPalette(sprite, paletteTable);
}

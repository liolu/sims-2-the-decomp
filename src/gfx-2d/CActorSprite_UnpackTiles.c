#include "classes.h"
#include "m2c.h"
#include "nds_regs.h"

M2C_UNK File_Decompress(M2C_UNK, s32);
extern s32 gScreen;

/* Decompresses data source into sprite VRAM, at the reserved tile (+0x46) of sprite self. */
void CActorSprite_UnpackTiles(CActorSprite *self, M2C_UNK source) {
    File_Decompress(source, (gScreen << 0x15) + HW_OBJ_VRAM + (self->tileStart << 5));
}

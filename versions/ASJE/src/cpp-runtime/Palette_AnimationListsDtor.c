#include "m2c.h"

M2C_UNK __cxa_vec_cleanup(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *);
extern M2C_UNK gPaletteAnims;
extern M2C_UNK Palette_AnimationListDtor;

/* Static destructor of the two lists of palette animations, one per screen. */
void Palette_AnimationListsDtor(void) {
    __cxa_vec_cleanup(&gPaletteAnims, 2, 0x34, &Palette_AnimationListDtor);
}

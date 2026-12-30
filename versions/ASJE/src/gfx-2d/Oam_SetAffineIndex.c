#include "m2c.h"

/* Writes the affine matrix index affineIndex (0 to 31) into the attributes of an OAM entry. */
void Oam_SetAffineIndex(void *attributes, s32 affineIndex) {
    M2C_FIELD(attributes, u16 *, 2) = (u16) (M2C_FIELD(attributes, u16 *, 2) & ~0x3E00);
    M2C_FIELD(attributes, u16 *, 2) = (u16) (M2C_FIELD(attributes, u16 *, 2) | (affineIndex << 9));
}

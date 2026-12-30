/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Reads the affine matrix index (0 to 31) from the attributes of an OAM entry. */
u16 Oam_GetAffineIndex(void *attributes) {
    return (u16) (((s32) M2C_FIELD(attributes, u16 *, 2) >> 9) & 0x1F);
}

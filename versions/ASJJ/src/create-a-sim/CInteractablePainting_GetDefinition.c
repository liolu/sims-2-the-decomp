/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern M2C_UNK gPaintingDefinitions;

/* Returns the painting definition in gPaintingDefinitions: blank canvas, or the quality read from bits 3 and up of
 * the painting flag at +0x300. */
M2C_UNK *CInteractablePainting_GetDefinition(CInteractablePainting *self) {
    u8 temp_r1;

    temp_r1 = M2C_FIELD(self->painting, u8 *, 0x300);
    if (!(temp_r1 & 1)) {
        return &gPaintingDefinitions;
    }
    return (M2C_UNK *) (((((s32) temp_r1 >> 3) + 1) * 0x12) + (s32) &gPaintingDefinitions);
}

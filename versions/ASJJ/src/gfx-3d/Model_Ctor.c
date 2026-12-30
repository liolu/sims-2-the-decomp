/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK ModelRes_Ctor(void *);

/* Builds an empty 3D model: not loaded, full drawing, resource at +0x58 initialised. */
void *Model_Ctor(void *model) {
    M2C_FIELD(model, s8 *, 0) = 0;
    M2C_FIELD(model, s8 *, 1) = 0;
    ModelRes_Ctor(model + 0x58);
    return model;
}

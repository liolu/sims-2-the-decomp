#include "m2c.h"

/* Returns the size in bytes of the animation object needed for animation anim and model model. */
s32 NNS_G3dAnmObjCalcSizeRequired(u8 *anim, void *model) {
    u8 category;

    category = *anim;
    switch (category) {                              /* irregular */
        case 0x4D:
            return ((M2C_FIELD(model, u8 *, 0x18) * 2) + 0x1C) & ~3;
        case 0x4A:
        case 0x56:
            return ((M2C_FIELD(model, u8 *, 0x17) * 2) + 0x1C) & ~3;
        default:
            return 0;
    }
}

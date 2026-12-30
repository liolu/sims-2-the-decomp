#include "m2c.h"
extern M2C_UNK data_0213dc8c;

/* Returns 1 if font font is loaded; variant = 1 selects its extended character variant. */
s32 Font_IsLoaded(s32 font, s32 variant) {
    s32 variantOffset;
    s32 fontOffset;
    variantOffset = variant * 28;
    fontOffset    = font * 56;
    if (*(s32 *) (variantOffset + ((u8 *) &data_0213dc8c + fontOffset)) != 0) {
        return 1;
    }
    return 0;
}

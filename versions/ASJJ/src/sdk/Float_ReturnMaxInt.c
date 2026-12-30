#include "m2c.h"

/* Always returns 0x7FFFFFFF; probably a support function of the software floating point, exact role unknown. */
s32 Float_ReturnMaxInt(void) {
    return 0x7FFFFFFF;
}

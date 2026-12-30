#include "m2c.h"

/* Copy constructor of a fixed point number: copies the word of src into dest. */
void Fx_CopyCtor(s32 *dest, s32 *src) {
    *dest = *src;
}

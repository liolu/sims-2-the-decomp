#include "m2c.h"

/* Converts a wide character to a byte without conversion: writes wideChar into dest and returns 1, or 0 if the
 * pointer is null. */
s32 __wctomb_noconv(s8 *dest, s8 wideChar) {
    if (dest == NULL) {
        return 0;
    }
    *dest = wideChar;
    return 1;
}

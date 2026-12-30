#include "m2c.h"

/* MSL library function: converts one byte to a wide character without any encoding conversion. */
s32 __mbtowc_noconv(s16 *wideChar, u8 *source, s32 maxBytes) {
    if (source == NULL) {
        return 0;
    }
    if (maxBytes == 0) {
        return -1;
    }
    if (wideChar != NULL) {
        *wideChar = (s16) *source;
    }
    if (*source == 0) {
        return 0;
    }
    return 1;
}

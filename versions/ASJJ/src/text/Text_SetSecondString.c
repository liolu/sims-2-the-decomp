/* compiler: 1.2/sp2p3  */
#include "m2c.h"

extern u8 gTextParam2;

/* Copies string string into text parameter @2 (gTextParam2). */
void Text_SetSecondString(u8 *string) {
    u8 *src;
    u8 *dst;

    src = string;
    dst = &gTextParam2;
    if ((src != NULL) && (*src != 0)) {
        do {
            if (*src >= 0xF0) {  // first byte of a two-byte character
                *dst++ = *src++;
            }
            *dst = *src;
            dst += 1;
            src += 1;
        } while (*src != 0);
    }
    *dst = 0;
}

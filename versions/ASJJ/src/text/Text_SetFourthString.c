/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

extern u8 gTextParam4;

/* Copies string string into text parameter @4 (gTextParam4). */
void Text_SetFourthString(u8 *string) {
    u8 *src;
    u8 *dst;

    src = string;
    dst = &gTextParam4;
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

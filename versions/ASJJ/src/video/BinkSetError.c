/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

extern u8 gBinkError;

/* Copies the error text message into the gBinkError buffer, for example "Not a Bink file.". */
void BinkSetError(u8 *message) {
    u8 *src;
    u8 *dst;

    src = message;
    dst = &gBinkError;
loop_1:
    *dst = *src;
    if (*src != 0) {
        dst += 1;
        src += 1;
        goto loop_1;
    }
}

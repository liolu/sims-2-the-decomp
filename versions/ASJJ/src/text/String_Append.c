/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Appends string string to the end of string arg0 and returns arg0 (like strcat). */
u8 *String_Append(u8 *arg0, u8 *string) {
    u8 *dst;
    u8 *src;
    u8 c;

    dst = arg0;
    src = string;
    c   = *dst;
    while (c != 0) {
        dst++;
        c = *dst;
    }
    c = *src;
    while (c != 0) {
        *dst = *src;
        dst++;
        src++;
        c = *src;
    }
    *dst = c;
    return arg0;
}

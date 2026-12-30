/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK gTextParam1;

/* Copies string string into text parameter paramIndex (0 = @1), 64 bytes each. */
void Text_SetStringParam(u8 *string, s32 paramIndex) {
    u8 *dst = (u8 *) &gTextParam1 + (paramIndex << 6);
    if (string != NULL && *(volatile u8 *) string != 0) {
        do {
            if (string[0] >= 0xF0) {  // first byte of a two-byte character
                *dst++ = *string++;
            }
            *dst++ = string[0];
            string++;
        } while (string[0] != 0);
    }
    *dst = 0;
}

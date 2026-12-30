/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK MI_CpuCopy8(M2C_UNK, s32, s32);
s32 strlen(M2C_UNK);

/* Copies string (bytes) into dest, including the final zero; mostly used for player names. */
void String_Copy(s32 dest, M2C_UNK string) {
    s32 length;

    length = strlen(string);
    MI_CpuCopy8(string, dest, length);
    *(s8 *) (dest + length) = 0;
}
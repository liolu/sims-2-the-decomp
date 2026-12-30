/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK MIi_CpuClearFast(s32, s32);

/* Fills size bytes at dest with the value value and returns dest. */
s32 Mem_Set(s32 dest, s32 value, u32 size) {
    volatile u32 fillWord;
    u32 pattern;
    u32 tail;
    u32 wordCount;
    u8 *bytes;
    u32 i;
    u32 k;
    u32 lead;

    pattern = value;
    pattern = pattern | (pattern << 8);
    pattern = pattern | (pattern << 16);
    if ((dest & 3) == 0 && (size & 3) == 0) {
        fillWord = pattern;
        MIi_CpuClearFast(fillWord, dest);
    } else {
        bytes = (u8 *) dest;
        lead  = 4 - ((u32) bytes & 3);
        if (lead != 4) {
            if (size < lead) {
                lead = size;
            }
            for (k = 0; k < lead; k++) {
                bytes[k] = (u8) value;
            }
            size -= k;
            bytes += k;
        }
        wordCount = size >> 2;
        for (i = 0; i < wordCount; i++) {
            ((u32 *) bytes)[i] = pattern;
        }
        bytes += i * 4;
        tail = size & 3;
        for (k = 0; k < tail; k++) {
            bytes[k] = (u8) value;
        }
    }
    return dest;
}

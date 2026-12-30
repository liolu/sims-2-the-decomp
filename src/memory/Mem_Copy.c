/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK MIi_CpuCopyFast(u8 *, u8 *, s32);

/* Copies size bytes from src to dest, whatever the alignment, and returns dest. */
u8 *Mem_Copy(u8 *dest, u8 *src, u32 size) {
    u32 i;
    u32 tail;
    u32 remaining;
    u32 offset;
    u32 *destWords;
    u32 *srcWords;
    if (((u32) dest & 3) != 0) {
        goto unaligned;
    }
    if (((u32) src & 3) != 0) {
        goto unaligned;
    }
    if ((size & 3) != 0) {
        goto unaligned;
    }
    MIi_CpuCopyFast(src, dest, size);
    goto end;
unaligned:
    if (((u32) dest & 3) != 0) {
        goto bytes;
    }
    if (((u32) src & 3) == 0) {
        goto words;
    }
bytes:
    for (i = 0; i < size; i++) {
        dest[i] = src[i];
    }
    goto end;
words:
    destWords = (u32 *) dest;
    srcWords  = (u32 *) src;
    for (i = 0; i < (size >> 2); i++) {
        destWords[i] = srcWords[i];
    }
    tail      = size & 3;
    offset    = size - tail;
    remaining = tail - 1;
    if (tail != 0) {
        do {
            dest[offset] = src[offset];
            offset++;
        } while (remaining-- != 0);
    }
end:
    return dest;
}

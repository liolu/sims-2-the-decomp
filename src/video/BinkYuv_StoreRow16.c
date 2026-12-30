/* compiler: 1.2/sp3 */
#include "m2c.h"

void __copy_mem(void *, void *, s32);

/* Copies an already converted line of 16-bit pixels (start to end) to dst. Returns the end of the output. */
u8 *BinkYuv_StoreRow16(s32 arg0, u8 *dst, s32 start, s32 end) {
    s32 length = end - start;
    __copy_mem(dst, (void *) start, length);
    return dst + length;
}

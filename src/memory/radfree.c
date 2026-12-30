/* compiler: 1.2/sp3 */
#include "m2c.h"
typedef void (*FP)(s32);
void OS_FreeToHeap(s32, s32, s32);

/* Frees a block given by radmalloc, with the game function or the system heap depending on the byte stored before
 * the block. */
void radfree(u8 *block) {
    u8 offset;

    if (block == 0) {
        return;
    }
    if (block[-2] == 3) {
        offset = block[-1];
        ((FP) * (s32 *) (block - 8))((s32) (block - offset));
        return;
    }
    offset = block[-1];
    OS_FreeToHeap(0, -1, (s32) (block - offset));
}

/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef u8 *(*AllocFn)(u32);
extern AllocFn gRadAlloc;
extern u32 gRadFree;
u8 *OS_AllocFromHeap(s32, s32, u32);

/* Allocates size bytes aligned on 32 for Bink, with the game function or the system heap. Returns 0 on failure or
 * zero size. */
void *radmalloc(u32 size) {
    u8 *block;
    u8 kind;
    u8 offset;
    if (size == 0 || size == (u32) -1) {
        return NULL;
    }
    if (gRadAlloc != NULL && (block = gRadAlloc(size + 0x40)) != NULL) {
        if (block == (u8 *) -1) {
            return NULL;
        }
        kind = 3;
    } else {
        block = OS_AllocFromHeap(0, -1, size + 0x40);
        if (block == NULL) {
            return NULL;
        }
        kind = 0;
    }
    offset = 0x40 - ((u32) block & 0x1f);
    block += offset;
    block[-1] = offset;
    block[-2] = kind;
    if (kind == 3) {
        *(u32 *) (block - 8) = gRadFree;
    }
    return block;
}

#include "m2c.h"

typedef struct Func020ec710Hdr {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} Func020ec710Hdr;

/* Returns the size in bytes of a block allocated in an expanded heap, read from the header placed before the
 * pointer block. */
s32 NNS_FndGetSizeForMBlockExpHeap(void *block) {
    return ((Func020ec710Hdr *) block - 1)->unk_00;
}

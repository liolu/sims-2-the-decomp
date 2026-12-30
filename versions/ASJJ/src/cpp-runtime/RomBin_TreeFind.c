/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void *RomBin_TreeLowerBound(void *, u16 *, s32, void *);

/* Looks up a file id in the rom.bin cache tree and returns its node, or the end. */
void RomBin_TreeFind(void **result, void *tree, u16 *key) {
    void *temp_r0;

    temp_r0 = RomBin_TreeLowerBound(tree, key, M2C_FIELD(tree, s32 *, 4), tree + 4);
    if ((temp_r0 == (tree + 4)) || ((u32) *key < (u32) M2C_FIELD(temp_r0, u16 *, 0xC))) {
        *result = tree + 4;
        return;
    }
    *result = temp_r0;
}

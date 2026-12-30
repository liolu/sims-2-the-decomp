/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Performs a right rotation around a node of the red-black tree of the rom.bin cache. */
void RomBin_TreeRotateRight(void *arg0, void **node) {
    s32 temp_r3_2;
    void *temp_r2;
    void *temp_r3;

    temp_r2 = M2C_FIELD(arg0, void **, 0);
    if (*node == arg0) {
        *node = temp_r2;
    }
    M2C_FIELD(arg0, void **, 0) = (void *) M2C_FIELD(temp_r2, void **, 4);
    temp_r3                     = M2C_FIELD(temp_r2, void **, 4);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, s32 *, 8) = (s32) ((s32) arg0 | (M2C_FIELD(temp_r3, s32 *, 8) & 1));
    }
    M2C_FIELD(temp_r2, s32 *, 8) = (s32) ((M2C_FIELD(arg0, s32 *, 8) & ~1) | (M2C_FIELD(temp_r2, s32 *, 8) & 1));
    temp_r3_2                    = M2C_FIELD(arg0, s32 *, 8) & ~1;
    if (arg0 == M2C_FIELD(temp_r3_2, void **, 0)) {
        M2C_FIELD(temp_r3_2, void **, 0) = temp_r2;
    } else {
        M2C_FIELD(temp_r3_2, void **, 4) = temp_r2;
    }
    M2C_FIELD(temp_r2, void **, 4) = arg0;
    M2C_FIELD(arg0, s32 *, 8)      = (s32) ((s32) temp_r2 | (M2C_FIELD(arg0, s32 *, 8) & 1));
}

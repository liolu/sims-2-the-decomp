#include "m2c.h"

/* Library function: inserts the memory block block into the list list after prevBlock. */
void *InsertMBlock(void *list, void *block, void *prevBlock) {
    void *var_r3;

    M2C_FIELD(block, void **, 8) = prevBlock;
    if (prevBlock != NULL) {
        var_r3                             = M2C_FIELD(prevBlock, void **, 0xC);
        M2C_FIELD(prevBlock, void **, 0xC) = block;
    } else {
        var_r3                      = M2C_FIELD(list, void **, 0);
        M2C_FIELD(list, void **, 0) = block;
    }
    M2C_FIELD(block, void **, 0xC) = var_r3;
    if (var_r3 != NULL) {
        M2C_FIELD(var_r3, void **, 8) = block;
    } else {
        M2C_FIELD(list, void **, 4) = block;
    }
    return block;
}

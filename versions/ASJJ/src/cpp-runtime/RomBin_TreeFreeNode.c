#include "m2c.h"

M2C_UNK Mem_Delete(M2C_UNK);

/* Frees the memory of a node of the std::map tree of the rom.bin cache. */
void RomBin_TreeFreeNode(s32 arg0, M2C_UNK node) {
    Mem_Delete(node);
}

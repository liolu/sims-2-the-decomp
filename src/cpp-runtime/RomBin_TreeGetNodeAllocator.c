#include "m2c.h"

/* Internal accessor of the rom.bin cache tree: returns the node allocator. */
s32 RomBin_TreeGetNodeAllocator(s32 tree) {
    return tree + 4;
}

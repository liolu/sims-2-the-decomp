#include "m2c.h"

/* Internal accessor of the rom.bin cache tree: returns the key comparator. */
s32 RomBin_TreeGetComparator(s32 tree) {
    return tree + 8;
}

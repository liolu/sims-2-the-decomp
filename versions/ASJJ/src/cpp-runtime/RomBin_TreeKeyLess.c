#include "m2c.h"

/* std::less comparator of the keys of the rom.bin cache tree: returns 1 if the first u16 id is smaller. */
s32 RomBin_TreeKeyLess(s32 arg0, u16 *left, u16 *right) {
    if ((u32) *left < (u32) *right) {
        return 1;
    }
    return 0;
}

#include "m2c.h"

/* Returns the root node (+4) of the std::map tree of the rom.bin cache. */
s32 RomBin_TreeGetRoot(void *tree) {
    return M2C_FIELD(tree, s32 *, 4);
}

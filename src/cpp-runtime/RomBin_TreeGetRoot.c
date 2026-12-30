#include "m2c.h"

typedef struct Func020430dcObj {
    s32 unk_00;
    s32 unk_04;
} Func020430dcObj;

/* Returns the root node (+4) of the std::map tree of the rom.bin cache. */
s32 RomBin_TreeGetRoot(Func020430dcObj *tree) {
    return tree->unk_04;
}

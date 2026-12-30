#include "m2c.h"

/* Internal accessor of the std::map tree of the rom.bin cache: returns the address of its header node (+4). */
s32 RomBin_TreeGetHeader(s32 tree) {
    return tree + 4;
}

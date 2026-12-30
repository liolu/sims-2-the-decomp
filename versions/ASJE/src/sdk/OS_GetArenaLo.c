#include "m2c.h"

/* Returns the low address of the memory arena arenaId, read from the system table at 0x027FFDA0. */
s32 OS_GetArenaLo(s32 arenaId) {
    return ((s32 *) (0x027FF000 + 0xDA0))[arenaId];
}

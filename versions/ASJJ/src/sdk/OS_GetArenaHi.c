#include "m2c.h"

/* Returns the high address of the memory arena arenaId, read from the system table at 0x027FFDC4. */
s32 OS_GetArenaHi(s32 arenaId) {
    return ((s32 *) (0x027FF000 + 0xDC4))[arenaId];
}

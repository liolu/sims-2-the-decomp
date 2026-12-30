#include "m2c.h"

/* Library function: sets the low address of a memory arena. */
void OS_SetArenaLo(s32 arenaId, s32 address) {
    ((s32 *) (0x027FF000 + 0xDA0))[arenaId] = address;
}

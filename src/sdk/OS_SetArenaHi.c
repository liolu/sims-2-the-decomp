#include "m2c.h"

/* Library function: sets the high address of a memory arena. */
void OS_SetArenaHi(s32 arenaId, s32 address) {
    ((s32 *) (0x027FF000 + 0xDC4))[arenaId] = address;
}

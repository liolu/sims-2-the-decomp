/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 OS_GetConsoleType();
M2C_UNK OS_SetArenaLo(M2C_UNK, s32);
M2C_UNK OS_SetArenaHi(M2C_UNK, s32);
s32 OS_GetInitArenaLo(M2C_UNK);
s32 OS_GetInitArenaHi(M2C_UNK);
M2C_UNK OS_SetProtectionRegion1(s32);
M2C_UNK OS_SetProtectionRegion2(s32);
extern s32 data_021460fc;

/* Library function: initializes the additional memory arenas. */
void OS_InitArenaEx(void) {
    OS_SetArenaHi(2, OS_GetInitArenaHi(2));
    OS_SetArenaLo(2, OS_GetInitArenaLo(2));
    if ((data_021460fc != 0) && (*(u16 *) 0x027FFC40 != 2) && ((OS_GetConsoleType() & 3) != 1)) {
        return;
    }
    OS_SetProtectionRegion1(0x0200002B);
    OS_SetProtectionRegion2(0x023E0021);
}

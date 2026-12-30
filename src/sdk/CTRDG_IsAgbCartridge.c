/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 CTRDG_IsExisting();
s32 CTRDGi_IsAgbCartridgeAtInit();

/* Library function: tells whether a GBA cartridge is inserted. */
s32 CTRDG_IsAgbCartridge(void) {
    if ((CTRDG_IsExisting() != 0) && (CTRDGi_IsAgbCartridgeAtInit() != 0)) {
        return 1;
    }
    return 0;
}

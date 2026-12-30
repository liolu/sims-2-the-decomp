/* compiler: 1.2/sp2p3  */
#include "m2c.h"

s32 CTRDG_IsExisting();
s32 CTRDGi_GetAgbGameCodeAtInit();

/* Returns the 4-letter code of the GBA game in slot 2, or 0 if no cartridge is present. */
s32 CTRDG_GetAgbGameCode(void) {
    s32 var_r4;

    var_r4 = 0;
    if (CTRDG_IsExisting() != 0) {
        var_r4 = CTRDGi_GetAgbGameCodeAtInit();
    }
    return var_r4;
}

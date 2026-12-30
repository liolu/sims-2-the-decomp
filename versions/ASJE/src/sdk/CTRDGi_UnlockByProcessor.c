/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK OS_UnLockCartridge_Alias();
M2C_UNK OS_RestoreInterrupts(s32);

/* Library function: unlocks the cartridge bus held by this processor. */
void CTRDGi_UnlockByProcessor(s32 arg0, void *arg1) {
    if (M2C_FIELD(arg1, s32 *, 0) == 0) {
        OS_UnLockCartridge_Alias(arg0);
    }
    OS_RestoreInterrupts(M2C_FIELD(arg1, s32 *, 4));
}

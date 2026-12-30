/* compiler: 1.2/sp2p3 */
#include "m2c.h"
s32 OS_DisableInterrupts();
M2C_UNK OS_SleepThread(void *);
M2C_UNK OS_RestoreInterrupts(s32);
s32 CARDi_ReadRomIDCore();
M2C_UNK CARDi_EndTask();
extern M2C_UNK gCardCommon;

/* Returns the 32-bit id of the game card chip, after waiting for the card to be free. */
s32 CARDi_ReadRomID(void) {
    u8 *base = (u8 *) &gCardCommon;
    s32 saved;
    s32 ret;
    saved = OS_DisableInterrupts();
    while (*(s32 *) (base + 0x34) & 4) {
        OS_SleepThread(base + 0xD4);
    }
    *(s32 *) (base + 0x34) |= 4;
    OS_RestoreInterrupts(saved);
    *(s32 *) (base + 0x28) = 0;
    *(s32 *) (base + 0x2C) = 0;
    ret                    = CARDi_ReadRomIDCore();
    CARDi_EndTask();
    return ret;
}

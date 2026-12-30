/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK OS_WakeupThread(void *);
s32 OS_DisableInterrupts();
M2C_UNK OS_RestoreInterrupts(s32);
M2C_UNK FSi_CutFromList(void *);

/* Library function (cartridge files): finishes a command: removes the file from the queue, stores the result and
 * wakes the waiting threads. */
void FSi_ReleaseCommand(void *file, s32 result) {
    s32 irqState;

    irqState = OS_DisableInterrupts();
    FSi_CutFromList(file);
    M2C_FIELD(file, s32 *, 0xC)  = (s32) (M2C_FIELD(file, s32 *, 0xC) & ~0x4F);
    M2C_FIELD(file, s32 *, 0x14) = result;
    OS_WakeupThread(file + 0x18);
    OS_RestoreInterrupts(irqState);
}

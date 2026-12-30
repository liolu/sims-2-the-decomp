/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 OS_DisableInterrupts(void);
u16 OS_ReadOwnerOfLockWord(void *);
s32 OS_TryLockCartridge(void *);
void OS_RestoreInterrupts(s32);
void WaitByLoop(s32);

/* Library function: locks the cartridge bus for this processor. */
void CTRDGi_LockByProcessor(void *arg0, u32 *arg1) {
    for (;;) {
        arg1[1] = OS_DisableInterrupts();
        arg1[0] = OS_ReadOwnerOfLockWord((void *) 0x27FFFE8) & 0x40;
        if (arg1[0] != 0) {
            return;
        }
        if (OS_TryLockCartridge(arg0) == 0) {
            return;
        }
        OS_RestoreInterrupts(arg1[1]);
        WaitByLoop(1);
    }
}

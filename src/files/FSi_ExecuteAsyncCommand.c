/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

M2C_UNK OS_WakeupThread(void *);
s32 FSi_TranslateCommand(void *, s32);
void *FSi_NextCommand(s32);

/* Library function (cartridge files): runs the pending commands of an archive one after the other until one is
 * asynchronous or none is left. */
void FSi_ExecuteAsyncCommand(void *file) {
    s32 archive;
    s32 canceled;
    u32 irqState;
    void *cur;

    cur     = file;
    archive = M2C_FIELD(cur, volatile s32 *, 8);
    if (cur == NULL) {
        return;
    }
loop_3:
    irqState                            = OS_DisableInterrupts();
    M2C_FIELD(cur, volatile s32 *, 0xC) = (s32) (M2C_FIELD(cur, volatile s32 *, 0xC) | 0x40);
    if (M2C_FIELD(cur, volatile s32 *, 0xC) & 4) {
        canceled = 1;
    } else {
        canceled = 0;
    }
    if (canceled != 0) {
        OS_WakeupThread(cur + 0x18);
        OS_RestoreInterrupts(irqState);
        return;
    }
    M2C_FIELD(cur, volatile s32 *, 0xC) = (s32) (M2C_FIELD(cur, volatile s32 *, 0xC) | 8);
    OS_RestoreInterrupts(irqState);
    if (FSi_TranslateCommand(cur, M2C_FIELD(cur, volatile s32 *, 0x10)) == 6) {
        return;
    }
    cur = FSi_NextCommand(archive);
    if (cur == NULL) {
        return;
    }
    goto loop_3;
}

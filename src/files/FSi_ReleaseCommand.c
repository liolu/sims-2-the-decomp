/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020fee08Obj {
    u8 unk_00[0xC];
    s32 unk_0C;
    u8 unk_10[0x4];
    s32 unk_14;
    u8 unk_18[0x4];
} Func020fee08Obj;

void OS_WakeupThread(void *);
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32);
void FSi_CutFromList(Func020fee08Obj *);

/* Library function (cartridge files): finishes a command: removes the file from the queue, stores the result and
 * wakes the waiting threads. */
void FSi_ReleaseCommand(Func020fee08Obj *file, s32 result) {
    s32 irqState;

    irqState = OS_DisableInterrupts();
    FSi_CutFromList(file);
    file->unk_0C = file->unk_0C & ~0x4F;
    file->unk_14 = result;
    OS_WakeupThread(file->unk_18);
    OS_RestoreInterrupts(irqState);
}

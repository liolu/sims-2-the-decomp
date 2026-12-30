/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

typedef struct Func020ff7e4Obj {
    u8 unk_00[0xC];
    // volatile: status word re-read back to back with no store between (ldr [r6, #12] twice), polled around a sleep
    volatile s32 unk_0C;
    u8 unk_10[0x4];
    s32 unk_14;
    u16 unk_18;
} Func020ff7e4Obj;

void OS_SleepThread(u16 *);
s32 FSi_ExecuteSyncCommand(void *);

/* Library function (cartridge files): waits until the asynchronous operation of a file is done; returns 1 on
 * success. */
s32 FS_WaitAsync(Func020ff7e4Obj *file) {
    s32 busy;
    s32 busy2;
    s32 owner;
    u32 irqState;

    owner    = 0;
    irqState = OS_DisableInterrupts();
    if (file->unk_0C & 1) {
        busy = 1;
    } else {
        busy = 0;
    }
    if (busy != 0) {
        if (!(file->unk_0C & 0x44)) {
            owner = 1;
        } else {
            owner = 0;
        }
        if (owner != 0) {
            file->unk_0C |= 4;
            do {
                OS_SleepThread(&file->unk_18);
            } while (!(file->unk_0C & 0x40));
        } else {
            do {
                OS_SleepThread(&file->unk_18);
                if (file->unk_0C & 1) {
                    busy2 = 1;
                } else {
                    busy2 = 0;
                }
            } while (busy2 != 0);
        }
    }
    OS_RestoreInterrupts(irqState);
    if (owner != 0) {
        return FSi_ExecuteSyncCommand(file);
    }
    if (file->unk_14 == 0) {
        return 1;
    }
    return 0;
}

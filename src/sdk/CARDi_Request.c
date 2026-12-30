/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK OS_SleepThread(M2C_UNK);
M2C_UNK DC_FlushRange(s32 *, M2C_UNK);
M2C_UNK DC_WaitWriteBufferEmpty();
s32 OS_DisableInterrupts();
M2C_UNK OS_RestoreInterrupts(s32);
M2C_UNK OS_SpinWait(M2C_UNK);
s32 PXI_SendWordByFifo(M2C_UNK, s32 *, M2C_UNK);
s32 PXI_IsCallbackReady(M2C_UNK, M2C_UNK);

typedef struct Func02104708Obj {
    s32 *unk_00;
    s32 *unk_04;
    u8 unk_08[0x2C];
    /* The ROM rereads +0x34 right after testing it with no store between, and the wait loop polls
     * bit 0x20 until another context (the request-done callback) clears it. */
    // volatile: flag word shared with the completion callback (see above)
    volatile s32 unk_34;
} Func02104708Obj;

/* Library function: sends a card request to the ARM7, with retries. */
s32 CARDi_Request(Func02104708Obj *obj, s32 *buf, s32 tries) {
    s32 *first;
    s32 result;
    s32 state;
    s32 n;

    n = tries;
    if (!(obj->unk_34 & 2)) {
        obj->unk_34 = obj->unk_34 | 2;
        if (PXI_IsCallbackReady(0xB, 1) == 0) {
            do {
                OS_SpinWait(0x64);
            } while (PXI_IsCallbackReady(0xB, 1) == 0);
        }
        CARDi_Request(obj, NULL, 1);
    }
    DC_FlushRange(obj->unk_00, 0x40);
    DC_WaitWriteBufferEmpty();
retry:
    obj->unk_04 = buf;
    obj->unk_34 = obj->unk_34 | 0x20;
    while (PXI_SendWordByFifo(0xB, buf, 1) < 0) {
    }
    if (buf == NULL) {
        first = obj->unk_00;
        while (PXI_SendWordByFifo(0xB, first, 1) < 0) {
        }
    }
    state = OS_DisableInterrupts();
    if (obj->unk_34 & 0x20) {
        do {
            OS_SleepThread(0);
        } while (obj->unk_34 & 0x20);
    }
    OS_RestoreInterrupts(state);
    result = *obj->unk_00;
    if (result == 4) {
        n -= 1;
        if (n > 0) {
            goto retry;
        }
    }
    if (result == 0) {
        return 1;
    }
    return 0;
}

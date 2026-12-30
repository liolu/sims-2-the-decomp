/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK OS_SleepThread(M2C_UNK);
M2C_UNK DC_FlushRange(s32 *, M2C_UNK);
M2C_UNK DC_WaitWriteBufferEmpty();
s32 OS_DisableInterrupts();
M2C_UNK OS_RestoreInterrupts(s32);
M2C_UNK OS_SpinWait(M2C_UNK);
s32 PXI_SendWordByFifo(M2C_UNK, s32 *, M2C_UNK);
s32 PXI_IsCallbackReady(M2C_UNK, M2C_UNK);

/* Library function: sends a card request to the ARM7, with retries. */
s32 CARDi_Request(void *arg0, s32 *arg1, s32 arg2) {
    s32 *temp_r7;
    s32 temp_r0;
    s32 temp_r7_2;
    s32 var_r8;

    var_r8 = arg2;
    if (!(M2C_FIELD(arg0, volatile s32 *, 0x34) & 2)) {
        M2C_FIELD(arg0, volatile s32 *, 0x34) = (s32) (M2C_FIELD(arg0, volatile s32 *, 0x34) | 2);
        if (PXI_IsCallbackReady(0xB, 1) == 0) {
            do {
                OS_SpinWait(0x64);
            } while (PXI_IsCallbackReady(0xB, 1) == 0);
        }
        CARDi_Request(arg0, NULL, 1);
    }
    DC_FlushRange(M2C_FIELD(arg0, s32 **, 0), 0x40);
    DC_WaitWriteBufferEmpty();
loop_6:
    M2C_FIELD(arg0, s32 **, 4)            = arg1;
    M2C_FIELD(arg0, volatile s32 *, 0x34) = (s32) (M2C_FIELD(arg0, volatile s32 *, 0x34) | 0x20);
    do {

    } while (PXI_SendWordByFifo(0xB, arg1, 1) < 0);
    if (arg1 == NULL) {
        temp_r7 = M2C_FIELD(arg0, s32 **, 0);
        do {

        } while (PXI_SendWordByFifo(0xB, temp_r7, 1) < 0);
    }
    temp_r7_2 = OS_DisableInterrupts();
    if (M2C_FIELD(arg0, volatile s32 *, 0x34) & 0x20) {
        do {
            OS_SleepThread(0);
        } while (M2C_FIELD(arg0, volatile s32 *, 0x34) & 0x20);
    }
    OS_RestoreInterrupts(temp_r7_2);
    temp_r0 = *M2C_FIELD(arg0, s32 **, 0);
    if (temp_r0 == 4) {
        var_r8 -= 1;
        if (var_r8 > 0) {
            goto loop_6;
        }
    }
    if (temp_r0 == 0) {
        return 1;
    }
    return 0;
}

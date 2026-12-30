/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void DC_FlushRange(M2C_UNK, M2C_UNK);
void DC_WaitWriteBufferEmpty(void);
void MI_CpuCopy8(M2C_UNK, M2C_UNK, M2C_UNK);
void CARDi_EndBackupTask(M2C_UNK);
M2C_UNK CARDi_Request(M2C_UNK, M2C_UNK, M2C_UNK);

/* Library function: task that writes the backup memory and checks it. */
void CARDi_WriteAndVerifyBackup(s32 arg0) {
    u32 temp_r8;
    u32 var_r9;

    temp_r8 = arg0 + 0xE0;
loop_1:
    var_r9 = M2C_FIELD(arg0, u32 *, 0x20);
    if (var_r9 > 0x100U) {
        var_r9 = 0x100;
    }
    MI_CpuCopy8(M2C_FIELD(arg0, s32 *, 0x18), temp_r8, (s32) var_r9);
    DC_FlushRange(temp_r8, (s32) var_r9);
    DC_WaitWriteBufferEmpty();
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0xC)  = temp_r8;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), u32 *, 0x14) = var_r9;
    if ((CARDi_Request(arg0, 7, 0xA) != 0) && (CARDi_Request(arg0, 9, 1) != 0)) {
        M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x18) + var_r9);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + var_r9);
        M2C_FIELD(arg0, u32 *, 0x20) = (u32) (M2C_FIELD(arg0, u32 *, 0x20) - var_r9);
        if (M2C_FIELD(arg0, u32 *, 0x20) != 0) {
            goto loop_1;
        }
    }
    CARDi_EndBackupTask(arg0);
}

/* compiler: 1.2/sp2p3 */
#include "engine.h"
#include "m2c.h"

void DC_InvalidateRange(M2C_UNK, M2C_UNK);
void MI_CpuCopy8(M2C_UNK, M2C_UNK, M2C_UNK);
void CARDi_EndBackupTask(M2C_UNK);
M2C_UNK CARDi_Request(M2C_UNK, M2C_UNK, M2C_UNK);

/* Backup memory read task: reads by pages of 0x100 bytes (command 6) into a buffer, then copies to the destination
 * until the end. */
void CARDi_ReadBackup(s32 arg0) {
    u32 temp_r7;
    u32 var_r8;

    temp_r7 = arg0 + 0xE0;
loop_1:
    var_r8 = M2C_FIELD(arg0, u32 *, 0x20);
    if (var_r8 > 0x100U) {
        var_r8 = 0x100;
    }
    DC_InvalidateRange(temp_r7, 0x100);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0xC)  = (s32) M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x10) = temp_r7;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), u32 *, 0x14) = var_r8;
    if (CARDi_Request(arg0, 6, 1) != 0) {
        MI_CpuCopy8(temp_r7, M2C_FIELD(arg0, s32 *, 0x1C), (s32) var_r8);
        M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x18) + var_r8);
        M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + var_r8);
        M2C_FIELD(arg0, u32 *, 0x20) = (u32) (M2C_FIELD(arg0, u32 *, 0x20) - var_r8);
        if (M2C_FIELD(arg0, u32 *, 0x20) != 0) {
            goto loop_1;
        }
    }
    CARDi_EndBackupTask(arg0);
}

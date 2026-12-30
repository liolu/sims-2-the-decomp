/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Card_ShowRemovedScreen();
M2C_UNK MIi_UnlockCard();
M2C_UNK MIi_LockCard();
s32 FS_SeekFile();
s32 FS_ReadFile();
M2C_UNK FS_WaitAsync();
s32 CARDi_ReadRomID();
extern s32 data_021397ec;
extern M2C_UNK data_02139cac;
extern s32 data_027e0004;
extern M2C_UNK data_027e007c;

/* Returns the stored size of rom.bin file file, difference of two entries of the address table. */
s32 RomBin_GetFileSize(s32 file) {
    M2C_UNK saved_reg_r4;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r4;
    s32 temp_r5;
    s32 ok;
    s32 fileSize;
    u8 pending;

    fileSize = saved_reg_r4;
    if (M2C_FIELD(&data_027e007c, u8 *, 0x45) == 1) {
        if (M2C_FIELD(&data_027e007c, s32 *, 0xC) & 1) {
            pending = 1;
        } else {
            pending = 0;
        }
        if (pending != 0) {
            FS_WaitAsync(&data_027e007c);
        }
        M2C_FIELD(&data_027e007c, u8 *, 0x45) = 0U;
    }
    M2C_FIELD(&data_027e007c, u8 *, 0x45) = 1U;
    if (FS_SeekFile(&data_027e007c, file * 4, 0) == 0) {
        ok = 0;
        goto block_17;
    }
    if (FS_ReadFile(&data_027e007c, &data_02139cac, 8) != 8) {
        ok = 0;
        goto block_17;
    }
    M2C_FIELD(&data_027e007c, u8 *, 0x45) = 0U;
    fileSize                              = M2C_FIELD(&data_02139cac, s32 *, 4) - M2C_FIELD(&data_02139cac, s32 *, 0);
    if (M2C_FIELD(&data_02139cac, s32 *, 0) == -1) {
        temp_r0 = data_027e0004 & 0x40000000;
        if (temp_r0 != 0) {
            MIi_LockCard(temp_r0);
            temp_r5 = CARDi_ReadRomID();
            MIi_UnlockCard();
            if (temp_r5 != data_021397ec) {
                Card_ShowRemovedScreen();
            loop_15:
                goto loop_15;
            }
        }
    }
    ok = 1;
block_17:
    if (ok == 0) {
        temp_r0_2 = data_027e0004 & 0x40000000;
        if (temp_r0_2 != 0) {
            MIi_LockCard(temp_r0_2);
            temp_r4 = CARDi_ReadRomID();
            MIi_UnlockCard();
            if (temp_r4 != data_021397ec) {
                Card_ShowRemovedScreen();
            loop_21:
                goto loop_21;
            }
        }
        return 0;
    }
    return fileSize;
}

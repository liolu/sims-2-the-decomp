/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Card_ShowRemovedScreen();
M2C_UNK MIi_UnlockCard();
M2C_UNK MIi_LockCard();
s32 FS_SeekFile();
s32 FS_ReadFile();
s32 FS_ReadFileAsync();
M2C_UNK FS_WaitAsync();
s32 CARDi_ReadRomID();
extern s32 data_021397ec;
extern M2C_UNK data_02139cac;
extern s32 data_027e0004;
extern M2C_UNK data_027e007c;

/* Starts the asynchronous read of rom.bin file file into buffer *buffer; returns 1 if it started. */
s32 RomBin_ReadAsync(s32 file, s32 *buffer) {
    s32 temp_r0;
    s32 temp_r7;
    s32 ok;
    s32 start;
    s32 fileSize;
    u8 var_r0;

    if (M2C_FIELD(&data_027e007c, u8 *, 0x45) == 1) {
        if (M2C_FIELD(&data_027e007c, s32 *, 0xC) & 1) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 != 0) {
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
    start                                 = M2C_FIELD(&data_02139cac, s32 *, 0);
    M2C_FIELD(&data_027e007c, u8 *, 0x45) = 0U;
    fileSize                              = M2C_FIELD(&data_02139cac, s32 *, 4) - start;
    if (start == -1) {
        temp_r0 = data_027e0004 & 0x40000000;
        if (temp_r0 != 0) {
            MIi_LockCard(temp_r0);
            temp_r7 = CARDi_ReadRomID();
            MIi_UnlockCard();
            if (temp_r7 != data_021397ec) {
                Card_ShowRemovedScreen();
            loop_15:
                goto loop_15;
            }
        }
    }
    ok = 1;
block_17:
    if (ok == 0) {
        return 0;
    }
    M2C_FIELD(&data_027e007c, u8 *, 0x45) = 1U;
    if (FS_SeekFile(&data_027e007c, start, 0) == 0) {
        return 0;
    }
    temp_r0 = FS_ReadFileAsync(&data_027e007c, *buffer, fileSize);
    if (temp_r0 == fileSize) {
        return 1;
    }
    return 0;
}

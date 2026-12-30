/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 FS_OpenFile(M2C_UNK *, M2C_UNK *);
M2C_UNK FS_InitFile();
M2C_UNK FS_Init(M2C_UNK);
s32 FS_TryLoadTable(M2C_UNK *, s32);
extern M2C_UNK data_0213166c;
extern M2C_UNK data_02139b74;
extern M2C_UNK data_027e007c;

/* Initializes the file system and opens "rom.bin", the archive of all game data. */
void RomBin_Open(void) {
    FS_Init(3);
    FS_TryLoadTable(&data_02139b74, FS_TryLoadTable(NULL, 0));
    M2C_FIELD(&data_027e007c, s8 *, 0x45) = 0;
    M2C_FIELD(&data_027e007c, s8 *, 0x44) = 0;
    FS_InitFile();
    M2C_FIELD(&data_027e007c, s8 *, 0x45) = 1;
    if (FS_OpenFile(&data_027e007c, &data_0213166c) != 0) {
        M2C_FIELD(&data_027e007c, s8 *, 0x44) = 1;
    }
    M2C_FIELD(&data_027e007c, s8 *, 0x45) = 0;
}

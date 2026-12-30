/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

typedef struct Func0204460cFile {
    u8 unk_00[0x44];
    s8 unk_44;
    s8 unk_45;
    u8 unk_46[0x2];
} Func0204460cFile;

s32 FS_OpenFile(M2C_UNK *, M2C_UNK *);
M2C_UNK FS_InitFile(void *);
M2C_UNK FS_Init(M2C_UNK);
s32 FS_TryLoadTable(M2C_UNK *, s32);

/* Initializes the file system and opens "rom.bin", the archive of all game data. */
void RomBin_Open(void) {
    FS_Init(3);
    FS_TryLoadTable(&data_02139cb4, FS_TryLoadTable(NULL, 0));
    ((Func0204460cFile *) &data_027e007c)->unk_45 = 0;
    ((Func0204460cFile *) &data_027e007c)->unk_44 = 0;
    FS_InitFile(&data_027e007c);
    ((Func0204460cFile *) &data_027e007c)->unk_45 = 1;
    if (FS_OpenFile(&data_027e007c, &data_021317ac) != 0) {
        ((Func0204460cFile *) &data_027e007c)->unk_44 = 1;
    }
    ((Func0204460cFile *) &data_027e007c)->unk_45 = 0;
}

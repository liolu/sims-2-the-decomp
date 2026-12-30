#include "m2c.h"

M2C_UNK FSi_TranslateCommand(void *, M2C_UNK);

/* Library function (cartridge files): positions directly on directory dirId. */
void FSi_SeekDirDirect(void *file, s16 dirId) {
    M2C_FIELD(file, s32 *, 0xC)  = (s32) (M2C_FIELD(file, s32 *, 0xC) | 4);
    M2C_FIELD(file, s32 *, 0x2C) = (s32) M2C_FIELD(file, s32 *, 8);
    M2C_FIELD(file, s32 *, 0x34) = 0;
    M2C_FIELD(file, s16 *, 0x32) = 0;
    M2C_FIELD(file, s16 *, 0x30) = dirId;
    FSi_TranslateCommand(file, 2);
}

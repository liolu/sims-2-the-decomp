/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020ffc4cFile {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    u8 unk_14[0x4];
    s16 unk_18;
} Func020ffc4cFile;

/* Library function (cartridge files): initializes a file structure. */
void FS_InitFile(Func020ffc4cFile *file) {
    file->unk_00 = 0;
    file->unk_04 = file->unk_00;
    file->unk_18 = 0;
    file->unk_08 = 0;
    file->unk_10 = 0xE;
    file->unk_0C = 0;
}

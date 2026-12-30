/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Library function (cartridge files): initializes a file structure. */
void FS_InitFile(void *file) {
    M2C_FIELD(file, s32 *, 0)    = 0;
    M2C_FIELD(file, s32 *, 4)    = (s32) M2C_FIELD(file, s32 *, 0);
    M2C_FIELD(file, s16 *, 0x18) = 0;
    M2C_FIELD(file, s32 *, 8)    = 0;
    M2C_FIELD(file, s32 *, 0x10) = 0xE;
    M2C_FIELD(file, s32 *, 0xC)  = 0;
}

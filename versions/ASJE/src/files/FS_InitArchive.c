/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK MI_CpuFill8(void *, M2C_UNK, M2C_UNK);

/* Library function (cartridge files): zeroes an archive structure. */
void FS_InitArchive(void *archive) {
    MI_CpuFill8(archive, 0, 0x50);
    M2C_FIELD(archive, s16 *, 0xC) = 0;
    M2C_FIELD(archive, s16 *, 0xE) = 0;
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK FSi_InitRom();
extern s32 data_02147a78;

/* Library function (cartridge files): initializes the file system once. */
void FS_Init(s32 arg0) {
    if (data_02147a78 != 0) {
        return;
    }
    data_02147a78 = 1;
    FSi_InitRom(arg0);
}

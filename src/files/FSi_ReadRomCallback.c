/* compiler: 1.2/sp2p3 */
#include "m2c.h"
M2C_UNK CARDi_ReadRom(s32, M2C_UNK, M2C_UNK, s32, M2C_UNK *, s32, s32);
extern s32 data_02147f60;
extern M2C_UNK FSi_OnRomReadDone;

/* Library function (cartridge files): starts an asynchronous cartridge read. */
s32 FSi_ReadRomCallback(s32 archive, M2C_UNK dest, M2C_UNK source, s32 length) {
    CARDi_ReadRom(data_02147f60, source, dest, length, &FSi_OnRomReadDone, archive, 1);
    return 6;
}

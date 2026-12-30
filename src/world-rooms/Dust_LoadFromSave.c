/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Save_ReadBytes(s32, M2C_UNK);

/* Reads back the hotel dirt (State+0x4530): pile count per room (+8, 33 bytes), times per room (+0x2C) and global
 * time (+0xB0). */
void Dust_LoadFromSave(s32 dust) {
    Save_ReadBytes(dust + 8, 0x21);
    Save_ReadBytes(dust + 0x2C, 0x84);
    Save_ReadBytes(dust + 0xB0, 4);
}

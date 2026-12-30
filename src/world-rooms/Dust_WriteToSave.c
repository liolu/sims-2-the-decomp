/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Save_WriteBytes(s32, M2C_UNK);

/* Writes the hotel dirt (State+0x4530) to the save: pile count per room (+8), times (+0x2C) and global time
 * (+0xB0). */
void Dust_WriteToSave(s32 dust) {
    Save_WriteBytes(dust + 8, 0x21);
    Save_WriteBytes(dust + 0x2C, 0x84);
    Save_WriteBytes(dust + 0xB0, 4);
}

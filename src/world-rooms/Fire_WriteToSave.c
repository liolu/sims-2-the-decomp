/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Save_WriteBytes(s32, M2C_UNK);

/* Writes the fires (State+0x4620) to the save: 7 flame counters (+4) and 13 bytes of the times (+0xC). */
void Fire_WriteToSave(s32 fires) {
    Save_WriteBytes(fires + 4, 7);
    Save_WriteBytes(fires + 0xC, 0xD);
}

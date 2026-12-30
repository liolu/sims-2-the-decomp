/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Save_ReadBytes(s32, M2C_UNK);

/* Reads the fires (State+0x4620) back from the save: 7 flame counters (+4) and part of their times (only 13 bytes
 * at +0xC). */
void Fire_LoadFromSave(s32 fires) {
    Save_ReadBytes(fires + 4, 7);
    Save_ReadBytes(fires + 0xC, 0xD);
}

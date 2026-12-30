/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Save_WriteBytes(s32, M2C_UNK);

/* Writes to the save the 4 bytes at +0x1014 of the treasure map (State+0x41DC), the reserve consumed by the metal
 * detector. */
void Treasure_WriteCharge(s32 treasureMap) {
    Save_WriteBytes(treasureMap + 0x1014, 4);
}

#include "m2c.h"

M2C_UNK Save_WriteBytes(M2C_UNK, M2C_UNK);

/* Writes to the save the player's Sanity state (0x78 bytes, State+0x216C). */
void Sanity_WriteSave(M2C_UNK sanityData) {
    Save_WriteBytes(sanityData, 0x78);
}

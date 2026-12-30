#include "m2c.h"

M2C_UNK Save_ReadBytes(M2C_UNK, M2C_UNK);

/* Reads back from the save the player's Sanity state (0x78 bytes, State+0x216C). */
void Sanity_ReadSave(M2C_UNK sanityData) {
    Save_ReadBytes(sanityData, 0x78);
}

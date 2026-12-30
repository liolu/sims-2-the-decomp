/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Save_WriteBytes(s32, M2C_UNK);

/* Writes to the save the player data (State+0x18), in the same order as the read. */
void Player_WriteSave(s32 playerData) {
    Save_WriteBytes(playerData + 0xC, 4);
    Save_WriteBytes(playerData + 8, 3);
    Save_WriteBytes(playerData + 0x10, 0xC);
    Save_WriteBytes(playerData + 0x2144, 1);
    Save_WriteBytes(playerData + 0x2C, 0xC);
    Save_WriteBytes(playerData + 0x38, 1);
    Save_WriteBytes(playerData + 0x39, 1);
    Save_WriteBytes(playerData + 0x3A, 1);
    Save_WriteBytes(playerData + 0x43, 5);
    Save_WriteBytes(playerData + 0x48, 5);
    Save_WriteBytes(playerData + 0x50, 1);
    Save_WriteBytes(playerData + 0x54, 1);
    Save_WriteBytes(playerData + 0x58, 1);
    Save_WriteBytes(playerData + 0x5C, 0x14);
    Save_WriteBytes(playerData + 0x2128, 5);
    Save_WriteBytes(playerData + 0x1C, 8);
    Save_WriteBytes(playerData + 0x28, 4);
    Save_WriteBytes(playerData, 4);
    Save_WriteBytes(playerData + 4, 4);
    Save_WriteBytes(playerData + 0x24, 4);
}

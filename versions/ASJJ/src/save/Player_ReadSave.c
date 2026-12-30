/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Save_ReadBytes(s32, M2C_UNK);

/* Reads from the save the player data (State+0x18): pockets, collected items, plates, skills, aspiration and
 * counters. */
void Player_ReadSave(s32 playerData) {
    Save_ReadBytes(playerData + 0xC, 4);
    Save_ReadBytes(playerData + 8, 3);
    Save_ReadBytes(playerData + 0x10, 0xC);
    Save_ReadBytes(playerData + 0x214c, 1);
    Save_ReadBytes(playerData + 0x2C, 0xC);
    Save_ReadBytes(playerData + 0x38, 1);
    Save_ReadBytes(playerData + 0x39, 1);
    Save_ReadBytes(playerData + 0x3A, 1);
    Save_ReadBytes(playerData + 0x4b, 5);
    Save_ReadBytes(playerData + 0x50, 5);
    Save_ReadBytes(playerData + 0x58, 1);
    Save_ReadBytes(playerData + 0x5c, 1);
    Save_ReadBytes(playerData + 0x60, 1);
    Save_ReadBytes(playerData + 0x64, 0x14);
    Save_ReadBytes(playerData + 0x2130, 5);
    Save_ReadBytes(playerData + 0x1C, 8);
    Save_ReadBytes(playerData + 0x28, 4);
    Save_ReadBytes(playerData, 4);
    Save_ReadBytes(playerData + 4, 4);
    Save_ReadBytes(playerData + 0x24, 4);
}

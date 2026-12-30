#include "m2c.h"

M2C_UNK sprintf(s32, M2C_UNK *);
extern M2C_UNK data_02132c38;

/* Resets the player name (data+0x3B) to the default "Sim". */
void Player_ResetName(s32 data) {
    sprintf(data + 0x3B, &data_02132c38);
}

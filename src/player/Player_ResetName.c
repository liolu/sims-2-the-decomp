#include "globals.h"
#include "m2c.h"

M2C_UNK sprintf(s32, M2C_UNK *);

/* Resets the player name (data+0x3B) to the default "Sim". */
void Player_ResetName(s32 data) {
    sprintf(data + 0x3B, &data_02132d78);
}

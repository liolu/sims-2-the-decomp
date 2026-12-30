#include "m2c.h"

M2C_UNK Save_ReadBytes(M2C_UNK, M2C_UNK);

/* Reads from the save the 0x2C bytes of the goal state (State+0x2F78). */
void Goal_ReadSave(M2C_UNK goalData) {
    Save_ReadBytes(goalData, 0x2C);
}

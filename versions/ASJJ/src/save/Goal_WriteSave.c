#include "m2c.h"

M2C_UNK Save_WriteBytes(M2C_UNK, M2C_UNK);

/* Writes to the save the 0x2C bytes of the goal state (State+0x2F80). */
void Goal_WriteSave(M2C_UNK goalData) {
    Save_WriteBytes(goalData, 0x2C);
}

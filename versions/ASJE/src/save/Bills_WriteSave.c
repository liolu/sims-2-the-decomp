#include "m2c.h"

M2C_UNK Save_WriteBytes(M2C_UNK, M2C_UNK);

/* Writes the state of the bills (0x14 bytes, State+0x41E4) to the save. */
void Bills_WriteSave(M2C_UNK stream) {
    Save_WriteBytes(stream, 0x14);
}

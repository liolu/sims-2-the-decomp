#include "m2c.h"

M2C_UNK Save_ReadBytes(M2C_UNK, M2C_UNK);

/* Reads the state of the bills (0x14 bytes, State+0x41E4) back from the save. */
void Bills_ReadSave(M2C_UNK stream) {
    Save_ReadBytes(stream, 0x14);
}

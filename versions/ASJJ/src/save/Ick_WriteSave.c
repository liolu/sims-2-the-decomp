#include "m2c.h"

M2C_UNK Save_WriteBytes(M2C_UNK, M2C_UNK);

/* Writes to the save the list of ick piles (0x3C bytes, State+0x45EC). */
void Ick_WriteSave(M2C_UNK ickList) {
    Save_WriteBytes(ickList, 0x3C);
}

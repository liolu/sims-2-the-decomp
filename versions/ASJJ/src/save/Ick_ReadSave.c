#include "m2c.h"

M2C_UNK Save_ReadBytes(M2C_UNK, M2C_UNK);

/* Reads back from the save the list of ick piles (0x3C bytes, State+0x45EC). */
void Ick_ReadSave(M2C_UNK ickList) {
    Save_ReadBytes(ickList, 0x3C);
}

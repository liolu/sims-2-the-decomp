#include "m2c.h"

M2C_UNK Save_WriteBytes(M2C_UNK, M2C_UNK);

/* Writes 7 wardrobe bytes (game state +0xC) to the save: the choices of the 6 outfit types and the worn type (+6). */
void Clothing_WriteToSave(M2C_UNK arg0) {
    Save_WriteBytes(arg0, 7);
}

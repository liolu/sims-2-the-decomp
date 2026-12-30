#include "m2c.h"

M2C_UNK Save_ReadBytes(M2C_UNK, M2C_UNK);

/* Reads 7 wardrobe bytes (game state +0xC) from the save: the choices of the 6 outfit types and the worn type
 * (+6). */
void Clothing_LoadFromSave(M2C_UNK arg0) {
    Save_ReadBytes(arg0, 7);
}

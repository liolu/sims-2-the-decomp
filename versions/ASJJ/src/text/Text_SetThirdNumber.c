#include "m2c.h"

M2C_UNK Text_FormatNumber(M2C_UNK, M2C_UNK *);
extern M2C_UNK gTextParam3;

/* Puts number count into text parameter @3 (gTextParam3). */
void Text_SetThirdNumber(M2C_UNK count) {
    Text_FormatNumber(count, &gTextParam3);
}

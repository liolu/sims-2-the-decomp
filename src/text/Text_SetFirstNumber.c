#include "m2c.h"

M2C_UNK Text_FormatNumber(M2C_UNK, M2C_UNK *);
extern M2C_UNK gTextParam1;

/* Puts number count into text parameter @1 (gTextParam1). */
void Text_SetFirstNumber(M2C_UNK count) {
    Text_FormatNumber(count, &gTextParam1);
}

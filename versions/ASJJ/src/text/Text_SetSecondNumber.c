#include "m2c.h"

M2C_UNK Text_FormatNumber(M2C_UNK, M2C_UNK *);
extern M2C_UNK gTextParam2;

/* Puts number count into text parameter @2 (gTextParam2). */
void Text_SetSecondNumber(M2C_UNK count) {
    Text_FormatNumber(count, &gTextParam2);
}

#include "m2c.h"

M2C_UNK Text_FormatNumber(M2C_UNK, void *);
extern M2C_UNK gTextParam1;

/* Puts number count into text parameter paramIndex (0 = @1), 64 bytes each from gTextParam1. */
void Text_SetNumberParam(M2C_UNK count, s32 paramIndex) {
    Text_FormatNumber(count, (M2C_UNK *) ((s8 *) &gTextParam1 + (paramIndex << 6)));
}

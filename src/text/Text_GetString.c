/* compiler: 1.2/sp2p3  */
#include "globals.h"
#include "m2c.h"

s32 Text_DecodeString(M2C_UNK, M2C_UNK *, M2C_UNK);

/* Returns the text of id textId in the current language, decoded into a shared 0x400-byte buffer. */
M2C_UNK *Text_GetString(M2C_UNK textId) {
    if (Text_DecodeString(textId, &data_0213dfc8, 0x400) == 0) {
        return &data_0213dfc8;
    }
    return NULL;
}

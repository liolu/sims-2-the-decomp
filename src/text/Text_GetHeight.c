#include "m2c.h"
extern M2C_UNK data_0213dc48;
extern s32 gScreen;

/* Returns the height in pixels of the current font, or 0 if string string is empty. */
u8 Text_GetHeight(u8 *string) {
    u8 height = 0;
    if (*string != 0) {
        height = M2C_FIELD(*((M2C_UNK *) ((s8 *) &data_0213dc48 + (gScreen * 0x44))), u8 *, 8);
    }
    return height;
}

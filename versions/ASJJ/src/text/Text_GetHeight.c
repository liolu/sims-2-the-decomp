/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *font[2];
    u8 pad8[0x3C];
} FontSet;

extern FontSet data_0213d6a0[];
extern s32 gScreen;

/* Returns the height in pixels of the current font, or 0 if string string is empty. */
u8 Text_GetHeight(u8 *string) {
    u8 r = 0;
    if (*string != 0) {
        u8 a = data_0213d6a0[gScreen].font[0][8];
        u8 b = data_0213d6a0[gScreen].font[1][8];
        r    = b > a ? b : a;
    }
    return r;
}

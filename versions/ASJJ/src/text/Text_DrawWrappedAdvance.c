/* compiler: 1.2/sp2p3 */
#include "m2c.h"
s32 Text_DrawNextLine(s32, M2C_UNK, s32, M2C_UNK, u8 **, s32, s32 *);
extern M2C_UNK gTextContexts;
extern s32 gScreen;

/* Like Text_DrawWrapped, but *posY receives the vertical position below the last line. */
void Text_DrawWrappedAdvance(s32 firstTile, M2C_UNK posX, s32 *posY, M2C_UNK wrapWidth, u8 *str, s32 align) {
    s32 maxChars;
    s32 tile;
    u8 **pa;
    s32 *ps;
    u8 *tbl;
    s32 *idx;
    tile     = firstTile;
    maxChars = 0x7FFFFFFF;
    if (*str == 0) {
        return;
    }
    pa  = &str;
    ps  = &maxChars;
    idx = &gScreen;
    tbl = (u8 *) &gTextContexts;
    do {
        tile = Text_DrawNextLine(tile, posX, *posY, wrapWidth, pa, align, ps);
        *posY += *(s32 *) (tbl + *idx * 0x44 + 0x1C);
    } while (*str != 0);
}

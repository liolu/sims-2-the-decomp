/* compiler: 1.2/sp2p3 */
#include "m2c.h"
s32 Text_DrawNextLine(s32, M2C_UNK, s32, M2C_UNK, u8 **, s32, s32 *);
extern M2C_UNK gTextContexts;
extern s32 gScreen;

/* Draws string string over several lines wrapWidth pixels wide from (posX, posY), using tiles from firstTile, with
 * alignment align. */
void Text_DrawWrapped(s32 firstTile, M2C_UNK posX, s32 posY, M2C_UNK wrapWidth, u8 *string, s32 align) {
    s32 maxChars;
    s32 tile;
    s32 lineY;
    u8 **pa;
    s32 *ps;
    u8 *tbl;
    s32 *idx;
    tile     = firstTile;
    maxChars = 0x7FFFFFFF;
    lineY    = posY;
    if (*string == 0) {
        return;
    }
    pa  = &string;
    ps  = &maxChars;
    idx = &gScreen;
    tbl = (u8 *) &gTextContexts;
    do {
        tile = Text_DrawNextLine(tile, posX, lineY, wrapWidth, pa, align, ps);
        lineY += *(s32 *) (tbl + *idx * 0x44 + 0x1C);
    } while (*string != 0);
}

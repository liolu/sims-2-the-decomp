/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 *font[2];
    u8 pad8[0x3C];
} FontSet;

s32 Text_DrawString(s32, s32, s32, u8 *);
s32 Text_MeasureWidth(u8 *);
extern FontSet data_0213d6a0[];
extern s32 gScreen;

static inline u8 LineHeight(u8 *text) {
    u8 r = 0;
    if (*text != 0) {
        u8 a = data_0213d6a0[gScreen].font[0][8];
        u8 b = data_0213d6a0[gScreen].font[1][8];
        r    = b > a ? b : a;
    }
    return r;
}

/* Draws string string on one line at pixel (posX, posY) using tiles from firstTile. align: 1 centred, 2 right, 4
 * vertically centred, 8 bottom. */
s32 Text_DrawLine(s32 firstTile, s32 posX, s32 posY, u8 *string, s32 align) {
    if (align == 1) {
        posX -= (Text_MeasureWidth(string) + 1) / 2;
    } else if (align == 2) {
        posX -= Text_MeasureWidth(string);
    }
    if (align == 4) {
        posY -= (LineHeight(string) + 1) / 2;
    } else if (align == 8) {
        posY -= LineHeight(string);
    }
    return Text_DrawString(firstTile, posX, posY, string);
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 pad[8];
    u8 h;
} Fnt;

u8 *Text_FindLineBreak(u8 *, s32);
s32 Text_MeasureWidth(u8 *);
s32 Text_DrawString(s32, s32, s32, u8 *);
extern Fnt *data_0213dc48[][0x11];
extern s32 gScreen;

/* Draws the next line of *cursor wrapped at width pixels, with alignment align and at most *charsLeft characters.
 * Returns the next tile. */
s32 Text_DrawNextLine(s32 tile, s32 posX, s32 posY, s32 width, u8 **cursor, s32 align, s32 *charsLeft) {
    u8 buf[0x64];
    u8 *lineEnd;
    u8 *src;
    u8 *dst;
    u8 c;
    s32 lineHeight;
    s32 t;

    lineEnd = Text_FindLineBreak(*cursor, width);
    if (lineEnd != 0) {
        src = *cursor;
        dst = buf;
        while (src != lineEnd && *charsLeft != 0) {
            c = *src;
            if (c == 0x40) {
                src += 1;
                *dst++ = c;
            }
            c      = *src++;
            *dst++ = c;
            *charsLeft -= 1;
        }
        *dst    = 0;
        *cursor = src;
        if (align == 1) {
            t = Text_MeasureWidth(buf) + 1;
            posX -= t / 2;
        } else if (align == 2) {
            posX -= Text_MeasureWidth(buf);
        }
        if (align == 4) {
            lineHeight = 0;
            if (buf[0] != 0) {
                lineHeight = ((Fnt **) data_0213dc48)[gScreen * 0x11]->h;
            }
            t = lineHeight + 1;
            posY -= t / 2;
        } else if (align == 8) {
            lineHeight = 0;
            if (buf[0] != 0) {
                lineHeight = ((Fnt **) data_0213dc48)[gScreen * 0x11]->h;
            }
            posY -= lineHeight;
        }
        tile = Text_DrawString(tile, posX, posY, buf);
        src  = *cursor;
        if (*src == 0xa) {
            *cursor = src + 1;
        }
        if (**cursor == 0x20) {
            do {
                *cursor += 1;
            } while (**cursor == 0x20);
        }
    }
    return tile;
}

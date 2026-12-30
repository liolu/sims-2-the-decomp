/* compiler: 1.2/sp2p3 */
#include "m2c.h"

u8 *Text_FindLineBreak(u8 *, s32);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
void Mem_Set(void *, s32, s32);

/* Draws the next line of a text: cuts it at the width arg3 (at most *arg6 characters), then skips the line feed and the
   spaces after it. */

/* Draws the next line of *cursor wrapped at arg3 pixels, with alignment align and at most *charsLeft characters.
 * Returns the next tile. */
s32 Text_DrawNextLine(s32 tile, s32 posX, s32 posY, s32 arg3, u8 **cursor, s32 align, s32 *charsLeft) {
    u8 buf[0x64];
    u8 *lineEnd;
    u8 *src;
    u8 *dst;

    src = *cursor;
    Mem_Set(buf, 0, 0x60);
    lineEnd = Text_FindLineBreak(src, arg3);
    if (lineEnd != 0) {
        src = *cursor;
        dst = buf;
        while (src != lineEnd && *charsLeft != 0) {
            if (*src == 0x40 || *src >= 0xF0) {
                *dst++ = *src++;
            }
            *dst++ = *src++;
            *charsLeft -= 1;
        }
        *dst    = 0;
        *cursor = src;
        tile    = Text_DrawLine(tile, posX, posY, buf, align);
        src     = *cursor;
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

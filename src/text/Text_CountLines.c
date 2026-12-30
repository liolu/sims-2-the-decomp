/* compiler: 1.2/sp2p3  */
#include "m2c.h"

u8 *Text_FindLineBreak();

/* Returns the number of lines of string string wrapped at width pixels. */
s32 Text_CountLines(s32 string, M2C_UNK width) {
    s32 lineCount;
    u8 *cursor;
    u8 ch;

    lineCount = 1;
    cursor    = Text_FindLineBreak();
    ch        = *cursor;
    if (ch != 0) {
        do {
            if (ch == 0xA) {
                cursor += 1;
            }
            if (*cursor == 0x20) {
                do {
                    cursor += 1;
                } while (*cursor == 0x20);
            }
            lineCount += 1;
            cursor = Text_FindLineBreak(cursor, width);
            ch     = *cursor;
        } while (ch != 0);
    }
    return lineCount;
}

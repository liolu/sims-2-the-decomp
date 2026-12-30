/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gState[];
extern u8 data_0213e420;
extern u8 data_02131f1c;

void Text_SetFont(s32 a, s32 b, s32 c);
u8 *Text_GetString(s32 a);
void strcpy(u8 *a, u8 *b);
s32 Text_DrawLine(s32 a, s32 b, s32 c, u8 *d, s32 e);
u8 *Text_FindLineBreak(u8 *a, s32 b);
void Text_SetNumberParam(s32 a, s32 b);
void Text_SetStringParam(u8 *a, s32 b);
s32 Sound_IsPlaying(s32 a);
s32 Sound_Play(s32 a);
void sprintf(u8 *a, u8 *b, u8 *c);
s32 Text_DrawNextLine(s32 a, s32 b, s32 c, s32 d, u8 **e, s32 f, s32 *g);

/* Page 1: shows the message received on opening (NPC +0x44, text +0x40, 4 parameters +0x2C), plays voice +0x48 and
 * offers to go back home. */
void CCellphoneMenu_UpdateIncomingMessage(u8 *self, s32 *textY, u8 *textBuf) {
    u8 *str;
    u8 *lineStart;
    s32 charLimit;
    u8 *cursor;
    u8 lineCount;
    u8 i;
    s32 scrollTop;

    if (self[0x861] != 0) {
        scrollTop = (s8) self[0x8a];
        if (scrollTop <= 0 && scrollTop < 4) {
            if ((s8) self[0x89] == 0) {
                Text_SetFont(6, 0, -1);
            } else {
                Text_SetFont(5, 0, -1);
            }
            str = Text_GetString(*(u16 *) (self + 0x44) + 0x143);
            strcpy(textBuf, str);
            *textY = Text_DrawLine(*textY, 0x80, -(s32) (s8) self[0x8a] * 0x14 + 0x2e, textBuf, 1);
        }
        charLimit = 0x7fffffff;
        str       = Text_GetString(*(s32 *) (self + 0x40));
        i         = 1;
        while (str != 0 && *str != 0) {
            str = Text_FindLineBreak(str, 0xaa);
            i   = (i + 1) & 0xff;
        }
        i = 0;
        do {
            if (i == 0 && *(s32 *) (self + i * 4 + 0x2c) == 0) {
                Text_SetStringParam((u8 *) (*(s32 *) gState + 0x53), 0);
            } else if ((self + i)[0x3c] != 0 || *(s32 *) (self + i * 4 + 0x2c) == 0) {
                Text_SetNumberParam(*(s32 *) (self + i * 4 + 0x2c), i);
            } else {
                Text_SetStringParam(Text_GetString(*(s32 *) (self + i * 4 + 0x2c)), i);
            }
            i = i + 1;
        } while (i < 4);
        str = Text_GetString(*(s32 *) (self + 0x40));
        strcpy(textBuf, str);
        lineStart = textBuf;
        lineCount = 1;
        if (*lineStart != 0) {
            do {
                scrollTop = (s8) self[0x8a];
                if (scrollTop - lineCount <= 0 && lineCount - scrollTop < 4) {
                    if ((s8) self[0x89] == lineCount) {
                        Text_SetFont(6, 0, -1);
                    } else {
                        Text_SetFont(5, 0, -1);
                    }
                    cursor    = lineStart;
                    *textY    = Text_DrawNextLine(*textY, 0x80, (lineCount - (s8) self[0x8a]) * 0x14 + 0x2e, 0xaa, &cursor, 1,
                                                  &charLimit);
                    lineStart = cursor;
                } else {
                    lineStart = Text_FindLineBreak(lineStart, 0xaa);
                }
                lineCount = lineCount + 1;
            } while (*lineStart != 0);
        }
        data_0213e420 = lineCount;
        if (self[0x25] != 0) {
            if (Sound_IsPlaying(*(s32 *) (self + 0x4c)) == 0) {
                *(s32 *) (self + 0x4c) = Sound_Play(*(s32 *) (self + 0x48));
                self[0x25]             = 0;
            }
        }
        scrollTop = (s8) self[0x8a];
        if (scrollTop - lineCount <= 0 && lineCount - scrollTop < 4) {
            if ((s8) self[0x89] == lineCount) {
                Text_SetFont(6, 0, -1);
            } else {
                Text_SetFont(5, 0, -1);
            }
            sprintf(textBuf, &data_02131f1c, Text_GetString(0x816));
            *textY = Text_DrawLine(*textY, 0x80, (lineCount - (s8) self[0x8a]) * 0x14 + 0x2e, textBuf, 1);
        }
        self[0x26] = 0;
        self[0x27] = 0;
        if ((s8) self[0x89] < lineCount) {
            self[0x27] = 1;
        }
        if ((s8) self[0x89] > 0) {
            self[0x26] = 1;
        }
    }
    if (self[0x8e] != 0) {
        *(s8 *) (self + 0x89) = (s8) (*(s8 *) (self + 0x89) + 1);
        if ((s32) * (s8 *) (self + 0x89) >= (s32) (data_0213e420 + 1)) {
            *(s8 *) (self + 0x89) = (s8) data_0213e420;
        }
        if ((s32) * (s8 *) (self + 0x89) > (s32) (*(s8 *) (self + 0x8a) + 3)) {
            (*(s8 *) (self + 0x8a))++;
        }
        return;
    }
    if (self[0x8f] != 0) {
        s8 t;
        *(s8 *) (self + 0x89) = (s8) (*(s8 *) (self + 0x89) - 1);
        t                     = *(s8 *) (self + 0x89);
        if ((s32) t >= (s32) (data_0213e420 + 1) || (s32) t < 0) {
            *(s8 *) (self + 0x89) = 0;
        }
        if ((s32) * (s8 *) (self + 0x89) < (s32) * (s8 *) (self + 0x8a)) {
            (*(s8 *) (self + 0x8a))--;
        }
        return;
    }
    if (self[0x90] == 0) {
        return;
    }
    if ((s8) self[0x89] == data_0213e420) {
        self[0x88]  = 0;
        self[0x861] = 1;
    }
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 FX_ModS32(s32, s32);
u8 *Text_GetString(s32);
void Text_SetFont(s32, s32, s32);
void Text_FillMapRow(s32, s32, s32, s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);

/* Draws one credits line on the options page: text 0xA69 + lineNumber modulo 0x1B4, handling the ^1, ^ and ~
 * codes; copy of the ending credits version. */
void COptionPageCredits_DrawLine(s32 arg0, s32 lineNumber) {
    u8 *string;
    s32 temp_r4;
    s32 textIndex;
    s32 rowIndex;
    s32 mapRow;

    temp_r4   = lineNumber;
    textIndex = FX_ModS32(temp_r4 - 1, 0x1B4);
    if (textIndex < 0) {
        textIndex += 0x1B4;
    }
    string   = Text_GetString(textIndex + 0xA69);
    rowIndex = temp_r4 & 0xF;
    temp_r4  = (rowIndex << 6) + 1;
    if (string[0] == 0x5E) {
        if (string[1] == 0x31) {
            Text_SetFont(3, 9, 0);
        } else {
            Text_SetFont(3, 3, 0);
        }
        string += 2;
    } else {
        Text_SetFont(3, 0, 0);
    }
    rowIndex = (rowIndex - 3) & 0xF;
    mapRow   = rowIndex << 1;
    Text_FillMapRow(0, mapRow, 0x20, 0);
    Text_FillMapRow(0, mapRow + 1, 0x20, 0);
    if (string[0] == 0) {
        return;
    }
    if (string[0] == 0x7E) {
        return;
    }
    Text_DrawLine(temp_r4, 0x80, rowIndex << 4, string, 1);
}

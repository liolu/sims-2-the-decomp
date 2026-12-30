/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 FX_ModS32(s32, s32);
u8 *Text_GetString(s32);
void Text_SetFont(s32, s32, s32);
void Text_FillMapRow(s32, s32, s32, s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);

/* Draws credits line line: text 0xA69 + line (0x1B4 lines looping); prefix ^1 gives color 9, another ^ color 3,
 * and ~ an empty line. */
void CCreditsMenu_DrawLine(s32 dummy, s32 line) {
    s32 textIndex;
    u8 *text;
    s32 row;
    s32 tile;
    s32 mapRow;
    s32 screenRow;

    textIndex = FX_ModS32(line - 1, 0x1B4);
    if (textIndex < 0) {
        textIndex += 0x1B4;
    }
    text = Text_GetString(textIndex + 0xA69);
    row  = line & 0xF;
    tile = (row << 6) + 1;
    if (text[0] == 0x5E) {
        if (text[1] == 0x31) {
            Text_SetFont(3, 9, 0);
        } else {
            Text_SetFont(3, 3, 0);
        }
        text += 2;
    } else {
        Text_SetFont(3, 0, 0);
    }
    screenRow = (row - 3) & 0xF;
    mapRow    = screenRow * 2;
    Text_FillMapRow(0, mapRow, 0x20, 0);
    Text_FillMapRow(0, mapRow + 1, 0x20, 0);
    if (text[0] == 0 || text[0] == 0x7E) {
        return;
    }
    Text_DrawLine(tile, 0x80, screenRow * 0x10, text, 1);
}

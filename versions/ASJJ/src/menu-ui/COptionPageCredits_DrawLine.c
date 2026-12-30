/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 FX_ModS32(s32, s32);
u8 *Text_GetString(s32);
void Text_SetFont(s32, s32, s32);
void Text_FillMapRow(s32, s32, s32, s32);
void Text_DrawLine(s32, s32, s32, u8 *, s32);

/* Draws one credits line on the options page: text 0xA69 + lineNumber modulo 0x1B4, handling the ^1, ^ and ~
 * codes; copy of the ending credits version. */
void COptionPageCredits_DrawLine(s32 dummy, s32 lineNumber) {
    s32 r;
    u8 *p;
    s32 t6;
    s32 idx;
    s32 t7;
    s32 t6_2;

    r = FX_ModS32(lineNumber - 1, 0x1B4);
    if (r < 0) {
        r += 0x1B4;
    }
    p   = Text_GetString(r + 0xA69);
    t6  = lineNumber & 0xF;
    idx = (t6 << 6) + 1;
    if (p[0] == 0x5E) {
        if (p[1] == 0x31) {
            Text_SetFont(3, 9, 0);
        } else {
            Text_SetFont(3, 3, 0);
        }
        p += 2;
    } else {
        Text_SetFont(3, 0, 0);
    }
    t6_2 = (t6 - 3) & 0xF;
    t7   = t6_2 * 2;
    Text_FillMapRow(0, t7, 0x20, 0);
    Text_FillMapRow(0, t7 + 1, 0x20, 0);
    if (p[0] == 0 || p[0] == 0x7E) {
        return;
    }
    Text_DrawLine(idx, 0x80, t6_2 * 0x10, p, 1);
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Text_SetStringParam(void *, s32);
s32 Text_DrawLine(s32, s32, s32, void *, s32);
void *Text_GetString(s32);
void Text_FormatGroupedNumber(void *);
extern u8 *gState;

/* Writes the 4 counters from gState +0x7C (aliens, bandits, vacuum earnings, detector earnings, texts 0x7DC to
 * 0x7DF); a too large number shows text 0x7DB. */
void CScreenStats_Draw(s32 arg0, s32 textTile) {
    s32 numberText[4];
    s32 i;
    s32 lineY;
    s32 count;
    s32 nextTile;
    s32 *p;

    nextTile = textTile;
    i        = 0;
    lineY    = 0x23;
    do {
        count = *(s32 *) ((u32) gState + (u32) i * 4 + 0x7c);
        if (count > 0x77359400 || count < 0) {
            Text_SetStringParam(Text_GetString(0x7DB), 0);
        } else {
            Text_FormatGroupedNumber(numberText);
            Text_SetStringParam(numberText, 0);
        }
        nextTile = Text_DrawLine(nextTile, 0x36, lineY, Text_GetString(i + 0x7DC), 0);
        lineY += 0x28;
        i += 1;
    } while (i < 4);
}

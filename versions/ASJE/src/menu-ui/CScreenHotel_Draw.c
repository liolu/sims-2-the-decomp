/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern GameState *gState;
extern u8 data_ov014_0214b4cc[];
extern u8 data_ov014_0214b4d0[];
s32 Hotel_GetScore(u8 *);
void Text_SetNumberParam(s32, s32);
u8 *Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, u8 *, s32);
void Text_FormatGroupedNumber(s32 *, s32);
void Text_SetStringParam(void *, s32);

/* Writes the hotel page: score, guests received (+0x84), money earned (+0x2F64), spent (+0x2F68) and net profit
 * with its sign. */
void CScreenHotel_Draw(s32 unused, s32 textTile) {
    s32 numberText[4];
    s32 nextTile;
    s32 zero;
    s32 tile;
    s32 netProfit;
    s32 negOne;

    Text_SetNumberParam(Hotel_GetScore(gState->hotel), 0);
    tile = Text_DrawLine(textTile, 0x5B, 0x21, Text_GetString(0x7D6), 0);
    Text_FormatGroupedNumber(numberText, gState->guestCount);
    Text_SetStringParam(numberText, 0);
    nextTile = Text_DrawLine(tile, 0x5B, 0x41, Text_GetString(0x7D7), 0);
    if (*(s32 *) ((u8 *) gState + 0x2000 + 0xF64) == 0xF423F) {
        Text_SetStringParam(Text_GetString(0x7DB), 0);
    } else {
        Text_FormatGroupedNumber(numberText, *(s32 *) ((u8 *) gState + 0x2000 + 0xF64));
        Text_SetStringParam(numberText, 0);
    }
    nextTile = Text_DrawLine(nextTile, 0x5B, 0x61, Text_GetString(0x7D8), zero = 0);
    if (*(s32 *) ((u8 *) gState + 0x2000 + 0xF68) == 0xF423F) {
        Text_SetStringParam(Text_GetString(0x7DB), zero);
    } else {
        Text_FormatGroupedNumber(numberText, *(s32 *) ((u8 *) gState + 0x2000 + 0xF68));
        Text_SetStringParam(numberText, zero);
    }
    tile      = Text_DrawLine(nextTile, 0x5B, 0x81, Text_GetString(0x7D9), zero);
    netProfit = *(s32 *) ((u8 *) gState + 0x2000 + 0xF64) - *(s32 *) ((u8 *) gState + 0x2000 + 0xF68);
    negOne    = -1;
    if (netProfit < 0) {
        netProfit = netProfit * negOne;
        Text_SetStringParam(data_ov014_0214b4cc, 0);
    } else {
        Text_SetStringParam(data_ov014_0214b4d0, 0);
    }
    Text_FormatGroupedNumber(numberText, netProfit);
    Text_SetStringParam(numberText, 1);
    Text_DrawLine(tile, 0x5B, 0xA1, Text_GetString(0x7DA), 0);
}

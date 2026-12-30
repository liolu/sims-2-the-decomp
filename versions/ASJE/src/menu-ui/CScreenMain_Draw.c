/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 Text_DrawLine(s32, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK Text_SetFont(M2C_UNK, M2C_UNK, M2C_UNK);
s32 Text_GetString(s32);

/* Writes centered titles under the 4 home buttons (texts 0x7C6 to 0x7C9): aspirations, hotel, skills and
 * statistics. */
void CScreenMain_Draw(s32 arg0, s32 textTile) {
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;

    Text_SetFont(3, 0, 0);
    temp_r4   = Text_DrawLine(textTile, 0x48, 0x4E, Text_GetString(0x7C6), 1);
    temp_r4_2 = Text_DrawLine(temp_r4, 0xB0, 0x4E, Text_GetString(0x7C7), 1);
    temp_r4_3 = Text_DrawLine(temp_r4_2, 0x48, 0x9E, Text_GetString(0x7C8), 1);
    Text_DrawLine(temp_r4_3, 0xB0, 0x9E, Text_GetString(0x7C9), 1);
}

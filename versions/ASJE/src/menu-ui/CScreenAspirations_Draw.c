/* compiler: 1.2/sp2p3 */
#include "m2c.h"

s32 Text_DrawLine(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
s32 Text_DrawWrapped(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK Text_SetFont(M2C_UNK, M2C_UNK, M2C_UNK);
s32 Text_GetString(s32);
extern u8 gState;

/* Writes the name of the chosen aspiration (text 0x7CA + gState +0x68), its benefit (0x7CE and following) and how
 * to progress (0x7D2 and following). */
void CScreenAspirations_Draw(void *unused0, s32 textTile) {
    s32 temp_r4;
    s32 nextTile;
    s32 descTile;
    u8 *p = *(u8 **) &gState;

    temp_r4 = *(s32 *) (p + 0x68);
    Text_SetFont(4, 0, 0);
    nextTile = Text_DrawLine(textTile, 0x4B, 0x28, Text_GetString(temp_r4 + 0x7CA), 0);
    Text_SetFont(3, 0, 0);
    descTile = Text_DrawWrapped(nextTile, 0x14, 0x5B, 0xD7, Text_GetString(temp_r4 + 0x7CE), 0);
    Text_DrawWrapped(descTile, 0x14, 0x89, 0xD7, Text_GetString(temp_r4 + 0x7D2), 0);
}

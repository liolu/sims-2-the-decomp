/* compiler: 1.2/sp2p3 */
#include "m2c.h"

M2C_UNK Text_SaveFont(void);
M2C_UNK Text_SetFont(s32, s32, s32);
s32 Text_GetString(s32);
s32 Text_DrawLine(s32, s32, s32, s32, s32);
M2C_UNK Text_RestoreFont(void);

/* Writes the names of the 5 skills (texts 0x95F to 0x963: creativity, business, body, charisma, mechanical), one
 * line every 32 pixels. */
s32 CScreenSkills_Draw(s32 arg0, s32 textTile) {
    s32 nextTile = textTile;
    s32 i;
    s32 skillName;

    Text_SaveFont();
    Text_SetFont(3, 0, -1);
    for (i = 0; i < 5; i++) {
        skillName = Text_GetString(i + 0x95F);
        nextTile  = Text_DrawLine(nextTile, 0x37, 0x17 + i * 0x20, skillName, 0);
    }
    Text_RestoreFont();
    return nextTile;
}

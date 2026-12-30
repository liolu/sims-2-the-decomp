/* compiler: 1.2/sp2p3 */
#include "m2c.h"

void Text_DrawLine(s32, s32, s32, s32, s32);
void Text_SetFont(s32, s32, s32);
s32 Text_GetString(s32);
void CCreateASim_Face_UpdateSelection(void *, s32);

/* Face page: shows the title (text 0x7E2) and handles the choice of one of the nine faces. */
void CCreateASim_Face_Update(void *self) {
    s32 title;
    Text_SetFont(3, 0, -1);
    title = Text_GetString(0x7E2);
    Text_DrawLine(1, 0x96, 0xD, title, 1);
    CCreateASim_Face_UpdateSelection(self, 0);
}

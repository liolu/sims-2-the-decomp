/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

void GPMenu_CTabGoals_ScrollToSelection(M2C_UNK);
void GPMenu_CTabGoals_DrawSelection(M2C_UNK);

/* Selects the goal located at height height in pixels in the list (16 pixels per line) and redraws the selection. */
void GPMenu_CTabGoals_SelectAtY(s32 tab, s32 height) {
    s32 line;

    line = (s32) (height - ((s32) M2C_FIELD(tab, s32 *, 0x52C) >> 0xC)) >> 4;
    if (line < 0) {
        return;
    }
    if (line >= (s32) M2C_FIELD(tab, s32 *, 0x510)) {
        return;
    }
    M2C_FIELD(tab, s32 *, 0x514) = (s32) M2C_FIELD((tab + (line * 4)), s32 *, 0x2D8);
    GPMenu_CTabGoals_ScrollToSelection(tab);
    GPMenu_CTabGoals_DrawSelection(tab);
}

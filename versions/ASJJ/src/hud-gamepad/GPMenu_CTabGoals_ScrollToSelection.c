/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 Fx_Negate(s32 *, s32 *);
void GPMenu_CTabGoals_DrawEntry(u8 *, s32);

/* Scrolls the goal list (7 visible lines) to show the selected entry +0x514 and shows or hides the arrows. */
void GPMenu_CTabGoals_ScrollToSelection(GPMenu_CTabGoals *self) {
    s32 scratch[7];
    u8 *entry;
    s32 line;
    s32 firstLine;
    s32 newTop;
    s32 selected;
    u8 *arrow;

    selected  = self->selectedIndex;
    entry     = (u8 *) self + 0x18 + (selected << 4);
    firstLine = self->topLine;
    line      = *(s32 *) (entry + 4);
    if (line < firstLine) {
        GPMenu_CTabGoals_DrawEntry(((u8 *) self), selected);
        newTop        = *(s32 *) (entry + 4);
        self->topLine = newTop;
        scratch[1]    = newTop << 16;
        Fx_Negate(&scratch[0], &scratch[1]);
        scratch[4]         = scratch[0];
        self->scrollTarget = scratch[0];
    } else if (line + *(s32 *) (entry + 8) >= firstLine + 7) {
        GPMenu_CTabGoals_DrawEntry(((u8 *) self), selected);
        newTop        = *(s32 *) (entry + 4) + *(s32 *) (entry + 8) - 7;
        self->topLine = newTop;
        scratch[3]    = newTop << 16;
        Fx_Negate(&scratch[2], &scratch[3]);
        scratch[5]         = scratch[2];
        self->scrollTarget = scratch[2];
    }
    selected = self->selectedIndex;
    if (selected < 0) {
        arrow                = self->upArrow;
        *(s32 *) (arrow + 4) = *(s32 *) (arrow + 4) & ~1;
        arrow                = self->downArrow;
        *(s32 *) (arrow + 4) = *(s32 *) (arrow + 4) & ~1;
        return;
    }
    arrow = self->upArrow;
    if (selected > 0) {
        *(s32 *) (arrow + 4) = *(s32 *) (arrow + 4) | 1;
    } else {
        *(s32 *) (arrow + 4) = *(s32 *) (arrow + 4) & ~1;
    }
    arrow = self->downArrow;
    if (self->selectedIndex < self->entryCount - 1) {
        *(s32 *) (arrow + 4) = *(s32 *) (arrow + 4) | 1;
        return;
    }
    *(s32 *) (arrow + 4) = *(s32 *) (arrow + 4) & ~1;
}

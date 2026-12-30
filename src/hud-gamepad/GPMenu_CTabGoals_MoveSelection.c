/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "m2c.h"

M2C_UNK GPMenu_CTabGoals_ScrollToSelection(void *);
M2C_UNK GPMenu_CTabGoals_DrawSelection(void *);

/* Moves the goal selection by one step, direction = 0 up, otherwise down, staying inside the list. */
void GPMenu_CTabGoals_MoveSelection(GPMenu_CTabGoals *self, s32 direction) {
    s32 numEntries;

    if (self->entryCount == 0) {
        return;
    }
    if (direction == 0) {
        self->selectedIndex = (s32) (self->selectedIndex - 1);
    } else {
        self->selectedIndex = (s32) (self->selectedIndex + 1);
    }
    if (self->selectedIndex < 0) {
        self->selectedIndex = 0;
    }
    numEntries = self->entryCount;
    if (self->selectedIndex >= numEntries) {
        self->selectedIndex = (s32) (numEntries - 1);
    }
    GPMenu_CTabGoals_ScrollToSelection(self);
    GPMenu_CTabGoals_DrawSelection(self);
}

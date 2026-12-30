/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK CActorSprite_SetFrame(void *, M2C_UNK);
M2C_UNK GPMenu_CTabGoals_MoveSelection(s32, u16);

/* Touch on an arrow of the Goals tab: pressed image, moves the selection by one step and waits 10 frames before
 * repeating. */
void GPMenu_CArrowButton_OnTouchStart(GPMenu_CArrowButton *self) {
    CActorSprite_SetFrame(self, 1);
    GPMenu_CTabGoals_MoveSelection(self->scale.x, self->id);
    self->scale.y = 0xA;
}

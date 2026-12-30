/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK GPMenu_CTabPockets_DragItem(s32, s32);

/* Moves a pocket item icon with the stylus and updates the two action buttons. */
void GPMenu_CPocketButton_OnTouchMove(GPMenu_CPocketButton *self) {
    volatile s32 scratch[5];
    s32 newX;
    s32 newY;
    s32 grabX;
    s32 grabY;
    if ((self->flags & 1) != 1) {
        return;
    }
    grabY         = self->scale.z;
    scratch[3]    = grabY;
    grabX         = self->scale.y;
    scratch[4]    = grabX;
    newX          = self->pos.z + grabX;
    scratch[0]    = newX;
    newY          = self->rot.x + grabY;
    scratch[1]    = newY;
    self->spriteX = newX;
    newY          = scratch[1];
    scratch[2]    = newY;
    self->spriteY = newY;
    GPMenu_CTabPockets_DragItem(self->scale.x, newY);
}

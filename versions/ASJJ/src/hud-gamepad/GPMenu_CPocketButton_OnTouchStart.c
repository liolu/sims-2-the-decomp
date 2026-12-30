/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

void GPMenu_CTabPockets_SelectItem(s32, u16);
void Sound_Play(s32);

/* Touch on a pocket item: plays sound 0x16A, remembers the offset from the stylus and selects the item. */
void GPMenu_CPocketButton_OnTouchStart(GPMenu_CPocketButton *self) {
    volatile s32 scratch[5];
    s32 touchY;
    s32 touchX;
    s32 grabCopy;
    s32 grabY;
    s32 grabX;

    if ((self->flags & 1) != 1) {
        return;
    }
    Sound_Play(0x16A);
    touchY        = self->pos.y;
    scratch[3]    = touchY;
    touchX        = self->pos.x;
    scratch[4]    = touchX;
    grabX         = self->spriteX - touchX;
    scratch[0]    = grabX;
    grabY         = self->spriteY - touchY;
    scratch[1]    = grabY;
    self->scale.y = grabX;
    grabCopy      = scratch[1];
    scratch[2]    = grabCopy;
    self->scale.z = grabCopy;
    GPMenu_CTabPockets_SelectItem(self->scale.x, self->id);
}

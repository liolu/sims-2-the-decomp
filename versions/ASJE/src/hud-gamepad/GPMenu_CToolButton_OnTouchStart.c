/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

M2C_UNK Sound_Play(s32);
M2C_UNK GPMenu_CTabPockets_SelectTool(s32, u16, s32);

/* Touch on a tool: plays sound 0x16A, remembers the offset from the stylus (+0x94, +0x98) and selects the tool. */
void GPMenu_CToolButton_OnTouchStart(GPMenu_CToolButton *self) {
    volatile s32 scratch[6];
    s32 touchY;
    s32 touchX;
    s32 grabX;
    s32 grabY;
    s32 grabCopy;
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
    GPMenu_CTabPockets_SelectTool(self->scale.x, self->id, touchY);
}

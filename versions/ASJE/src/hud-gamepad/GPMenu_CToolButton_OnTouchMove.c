/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

s32 GPMenu_IsToolOwned(s32);
void GPMenu_CTabPockets_DragTool(s32, s32);
extern u8 gState;

/* Moves the icon of an owned tool with the stylus and updates the use button. */
void GPMenu_CToolButton_OnTouchMove(GPMenu_CToolButton *self) {
    volatile s32 scratch[6];
    s32 newX;
    s32 newY;
    s32 grabY;
    s32 grabX;
    u8 *state;

    state = *(u8 **) &gState;
    if (GPMenu_IsToolOwned(*(s32 *) ((state + self->id * 4) + 0x4670)) == 0) {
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
    GPMenu_CTabPockets_DragTool(self->scale.x, newX);
}

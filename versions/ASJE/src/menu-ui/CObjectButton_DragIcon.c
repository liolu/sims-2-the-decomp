/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

extern GameState *gState;
void CObjectButton_StartTransition(void *);

/* Moves the furniture icon off the floor plan; starts the switch to the plan when the stylus enters it and the
 * room holds fewer than 14 objects. */
void CObjectButton_DragIcon(CObjectButton *self) {
    volatile s32 sp0;
    volatile s32 sp4;
    volatile s32 sp8;
    volatile s32 spC;
    volatile s32 sp10;
    s32 newX;
    s32 newY;
    s32 x;
    s32 y;
    u8 *hotelData;

    s32 grabY;
    s32 grabX;
    s32 t;
    grabY         = self->grabOffsetY;
    spC           = grabY;
    grabX         = self->grabOffsetX;
    sp10          = grabX;
    newX          = self->pos.z + grabX;
    sp0           = newX;
    newY          = self->rot.x + grabY;
    sp4           = newY;
    self->screenX = newX;
    t             = sp4;
    sp8           = t;
    self->screenY = t;
    x             = self->pos.z >> 12;
    y             = self->rot.x >> 12;
    hotelData     = (u8 *) gState->hotel;
    if (x < 0x30) {
        return;
    }
    if (x > 0xd0) {
        return;
    }
    if (y < 0x20) {
        return;
    }
    if (y > 0x8c) {
        return;
    }
    if (*(s32 *) (hotelData + *(s32 *) (hotelData + 0x2e0) * 0x58 + 0x54) >= 0xe) {
        return;
    }
    CObjectButton_StartTransition(self);
}

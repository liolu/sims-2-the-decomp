/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CObjectButton_EndTransition(void *, s32);
void CObjectButton_DragIcon(u8 *);
void CObjectButton_DragOnGrid(u8 *);

/* Follows the stylus while furniture is moved: switch animation, sliding off the plan or cell-by-cell movement. */
void CObjectButton_OnTouchMove(CObjectButton *self) {
    volatile s32 fr[5];
    s32 a, b, c, d, e;
    if (self->isUsed == 0) {
        return;
    }
    if (self->isPlaceable == 0) {
        return;
    }
    if (self->isDragging == 0) {
        return;
    }
    if (self->isInTransition != 0) {
        a                     = self->grabOffsetY;
        fr[3]                 = a;
        b                     = self->grabOffsetX;
        fr[4]                 = b;
        c                     = self->pos.z + b;
        fr[0]                 = c;
        d                     = self->rot.x + a;
        fr[1]                 = d;
        self->screenX         = c;
        e                     = fr[1];
        fr[2]                 = e;
        self->screenY         = e;
        c                     = self->transitionTimer;
        self->transitionTimer = c - 1;
        if (c != 0) {
            return;
        }
        CObjectButton_EndTransition(self, 0);
        return;
    }
    a = self->isFromPocket;
    if ((a != 0 && self->hasSwitchedArea == 0) || (a == 0 && self->hasSwitchedArea != 0)) {
        CObjectButton_DragIcon(((u8 *) self));
        return;
    }
    CObjectButton_DragOnGrid(((u8 *) self));
}

/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

void CObjectButton_StartTransition(void *);
void CPlacementMenu_ScrollBy(s32, s32, s32);
extern GameState *gState;

/* Scrolls the floor plan by 8 pixels when the stylus is within 16 pixels of the edge; far outside, turns the
 * furniture into an icon if the pocket holds fewer than 6 objects. */
void CObjectButton_AutoScroll(CObjectButton *self) {
    s32 x;
    s32 y;
    s32 leftMargin;
    s32 topMargin;
    s32 rightMargin;
    s32 bottomMargin;
    s32 scrollX;
    s32 scrollY;
    s32 isOutside;

    x            = (self->pos.z) >> 12;
    y            = (self->rot.x) >> 12;
    scrollX      = 0;
    leftMargin   = x - 40;
    scrollY      = 0;
    isOutside    = 0;
    topMargin    = y - 24;
    rightMargin  = 216 - x;
    bottomMargin = 148 - y;
    if ((leftMargin > 0) && (leftMargin <= 16)) {
        scrollX = -8;
    } else if ((rightMargin > 0) && (rightMargin <= 16)) {
        scrollX = 8;
    } else if ((leftMargin <= -8) || (rightMargin <= -8)) {
        isOutside = 1;
    }
    if ((topMargin > 0) && (topMargin <= 16)) {
        scrollY = -8;
    } else if ((bottomMargin > 0) && (bottomMargin <= 16)) {
        scrollY = 8;
    } else if ((topMargin <= -8) || (bottomMargin <= -8)) {
        isOutside = 1;
    }
    CPlacementMenu_ScrollBy((s32) self->menu, scrollX, scrollY);
    if (isOutside == 0) {
        return;
    }
    if (gState->pocketCount >= 6) {
        return;
    }
    CObjectButton_StartTransition(self);
}

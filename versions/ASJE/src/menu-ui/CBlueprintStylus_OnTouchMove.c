/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct Word020c0d98 {
    s32 value;
} Word020c0d98;

typedef struct Vec2_020c0d98 {
    s32 x;
    s32 y;
} Vec2_020c0d98;

void CPlacementMenu_DragScroll(s32, Word020c0d98, Word020c0d98);

/* Drags the room blueprint according to the gap between the initial touch point and the current stylus position. */
void CBlueprintStylus_OnTouchMove(CBlueprintStylus *self) {
    Word020c0d98 dx;
    Word020c0d98 dy;
    volatile Vec2_020c0d98 touchPos;
    s32 startY = self->rot.x;
    s32 startX;
    touchPos.y = startY;
    dy.value   = self->pos.y - startY;
    startX     = self->pos.z;
    touchPos.x = startX;
    dx.value   = self->pos.x - startX;
    CPlacementMenu_DragScroll(self->scale.x, dx, dy);
}

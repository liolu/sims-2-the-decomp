/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

/* Places text sprite self so that it is horizontally centred on point (centerX, centerY). */
void CActorSprite_CenterTextAt(CActorSprite *self, s32 centerX, s32 centerY) {
    volatile s32 tmp[4];
    s32 fxLeft;
    s32 fxTop;
    u32 width;
    width      = *(u16 *) &self->velocity.z;
    fxLeft     = centerX - (s32) (width >> 1);
    fxLeft     = fxLeft << 12;
    fxTop      = centerY << 12;
    tmp[0]     = fxLeft;
    tmp[2]     = fxLeft;
    self->posX = fxLeft;
    tmp[1]     = fxTop;
    tmp[3]     = fxTop;
    self->posY = fxTop;
}

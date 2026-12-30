/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

typedef struct {
    s32 x, y;
} Vec;

s32 FX_Div(s32 a, s32 b);

/* Starts startX gradual scale change of the sprite toward target x and y values over frames frames. */
void CActorSprite_StartScaleTween(CActorSprite *self, Vec targetScale, s32 frames) {
    volatile s32 fr[10];
    s32 r4;
    s32 startX;
    s32 startY;
    s32 step;

    if (frames == 0) {
        return;
    }
    r4                = frames << 12;
    fr[1]             = r4;
    fr[7]             = r4;
    startX            = self->scaleX;
    fr[6]             = startX;
    step              = FX_Div(targetScale.x - startX, r4);
    fr[0]             = step;
    fr[4]             = step;
    self->scaleStepX  = step;
    fr[3]             = r4;
    fr[9]             = r4;
    startY            = self->scaleY;
    fr[8]             = startY;
    step              = FX_Div(targetScale.y - startY, r4);
    fr[2]             = step;
    fr[5]             = step;
    self->scaleStepY  = step;
    self->tweenFrames = (u16) frames;
}

/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

/* Places the slider on its track from a ratio of 0 to 0x1000 (+0x90). */
void IActorStylusSlider_SetRatio(IActorStylusSlider *self, volatile s32 ratio) {
    volatile s32 tmp[19];
    s32 lr;
    s32 r2;
    s32 r3;
    s32 v;
    s64 p;

    self->scale.x = ratio;
    tmp[1]        = 0x800;
    tmp[7]        = 0x800;
    lr            = self->scale.y;
    tmp[16]       = lr;
    tmp[12]       = lr;
    tmp[10]       = lr;
    r3            = self->scale.z - lr;
    tmp[6]        = r3;
    tmp[11]       = r3;
    r2            = self->scale.x;
    p             = (s64) r2 * r3 + 0x800;
    v             = (s32) (p >> 12) + lr + 0x800;
    tmp[0]        = v;
    tmp[4]        = v;
    self->posX    = v;
    tmp[3]        = 0x800;
    tmp[9]        = 0x800;
    lr            = self->unk_9C;
    tmp[17]       = lr;
    tmp[15]       = lr;
    tmp[13]       = lr;
    r3            = self->unk_A0 - lr;
    tmp[8]        = r3;
    tmp[14]       = r3;
    r2            = self->scale.x;
    p             = (s64) r2 * r3 + 0x800;
    v             = (s32) (p >> 12) + lr + 0x800;
    tmp[2]        = v;
    tmp[5]        = v;
    self->posY    = v;
}

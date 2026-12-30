/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
extern "C" void NNSi_G3dModifyPolygonAttrMask(void *, s32, s32);

/* Prepares the fade: zeroes the counter, sets the duration and default actor, remembers whether its interaction is
 * enabled and reserves the material alpha. */
extern "C" void CFadeController_OnActivate(CFadeController *self) {
    s32 wasEnabled;
    u8 *p;
    u8 *q;
    u8 *t;
    self->frameCount  = 0;
    self->totalFrames = self->duration;
    if (self->target == 0) {
        self->target = (s32) self->actor;
    }
    wasEnabled = 0;
    p          = (u8 *) self->target;
    q          = *(u8 **) (p + 0x130);
    if (q != NULL) {
        if (*(u8 *) (q + 0x1c) != 0) {
            wasEnabled = 1;
        }
    }
    self->savedEnabled = (u8) wasEnabled;
    p                  = (u8 *) self->target;
    t                  = *(u8 **) (p + 0x1a8);
    q                  = t + *(u16 *) (t + 0xe);
    NNSi_G3dModifyPolygonAttrMask(t + *(s32 *) (q + 0xc), 0, 0x1f0000);
}

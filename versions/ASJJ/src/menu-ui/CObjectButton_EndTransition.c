/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"

typedef struct {
    s32 v;
} W;
extern s32 IActorStylus_SetRegionBox(void *, W, W, W, s32);
extern void CActorSprite_SetResource(void *, s32);
extern void CObjectButton_DragOnGrid(void *);

/* Ends the switch animation between list and plan: shows either the footprint on the plan or the icon; isReleased
 * non-zero = stylus lifted. */
void CObjectButton_EndTransition(CObjectButton *self, s32 isReleased) {
    s32 isOverPlan = 0;
    s32 ip         = 0;
    s32 r3         = 0;
    s32 a;
    s32 e;
    enum {
        ONE = 1
    } one;
    volatile s32 fr[11];

    a = self->rot.x >> 12;
    if (a > 0x18) {
        if (a < 0x94) {
            r3 = 1;
        }
    }
    if (r3 != 0) {
        if ((self->pos.z >> 12) > 0x28) {
            ip = 1;
        }
    }
    if (ip != 0) {
        if ((self->pos.z >> 12) < 0xD8) {
            isOverPlan = 1;
        }
    }
    a   = self->isFromPocket;
    one = ONE;
    ip  = one;
    r3  = 0;
    if (a != 0) {
        if (isOverPlan != 0) {
            r3 = ip;
        }
    }
    if (r3 == 0 && (a != 0 || isOverPlan != 0)) {
        ip = 0;
    }
    self->hasSwitchedArea = (u8) ip;
    self->isInTransition  = 0;

    if ((isOverPlan != 0) && (isReleased == 0)) {
        self->flags = self->flags & ~1;
        e           = self->halfHeight << 15;
        fr[3]       = e;
        fr[2]       = self->halfWidth << 15;
        fr[1]       = 0;
        fr[0]       = 0;
        IActorStylus_SetRegionBox(self, *(W *) &fr[0], *(W *) &fr[1], *(W *) &fr[2], e);
        e                 = -self->halfWidth << 14;
        fr[4]             = e;
        fr[5]             = -self->halfHeight << 14;
        self->grabOffsetX = e;
        e                 = fr[5];
        fr[10]            = e;
        self->grabOffsetY = e;
        CObjectButton_DragOnGrid(self);
        return;
    }
    self->flags   = self->flags | 1;
    self->scale.y = self->scale.y & ~1;
    fr[9]         = 0x10000;
    fr[8]         = 0x10000;
    fr[7]         = -0x10000;
    fr[6]         = -0x10000;
    IActorStylus_SetRegionBox(self, *(W *) &fr[6], *(W *) &fr[7], *(W *) &fr[8], 0x10000);
    CActorSprite_SetResource(self, (s32) self->user);
    self->flags = self->flags & ~0x10;
}

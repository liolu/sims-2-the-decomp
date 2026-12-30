/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32 a);
};

extern "C" {
void CController_Ctor(...);
void CAnimationControllerParams_Ctor(...);
extern u8 CAnimationController_vtable;

/* Constructor of the play-animation controller (type 3): animates its own actor if none is given at +0x20 of the
 * parameters. */
void *CAnimationController_Ctor(void *arg0, void *params) {
    u8 *self = (u8 *) arg0;
    CController_Ctor(self, params, self + 0x18);
    *(u8 **) self = &CAnimationController_vtable;
    CAnimationControllerParams_Ctor(self + 0x18);
    *(s16 *) (self + 0x10) = 3;
    ((VA *) self)->f3(*(s32 *) ((u8 *) params + 4));
    if (((CAnimationControllerParams *) (self + 0x18))->targetActor == 0) {
        ((CAnimationControllerParams *) (self + 0x18))->targetActor = *(s32 *) (self + 4);
    }
    return self;
}
}

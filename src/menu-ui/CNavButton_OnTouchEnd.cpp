/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"

extern "C" {
void CActorSprite_SetFrame(void *, s32);
void CStatPanelMenu_GoToScreen(void *, u16);
}

struct Fx {
    s32 v;
};

struct VA {
    virtual void f0();
    virtual void f1();
    virtual s32 f2(void *a, Fx b, Fx c);
};

/* End of touch: restores the normal frame and, if the stylus is still in the zone, goes to the page given by the
 * button number (+0xA). */
extern "C" void CNavButton_OnTouchEnd(void *self) {
    u8 *bytes = (u8 *) self;
    s32 isInside;
    VA *region;
    CActorSprite_SetFrame(self, 0);
    region   = (VA *) ((CNavButton *) bytes)->hitRegion;
    isInside = region->f2(self, *(Fx *) &((CNavButton *) bytes)->pos.z, *(Fx *) &((CNavButton *) bytes)->rot.x);
    if (isInside == 0) {
        return;
    }
    CStatPanelMenu_GoToScreen((void *) ((CNavButton *) bytes)->scale.x, ((CNavButton *) bytes)->id);
}

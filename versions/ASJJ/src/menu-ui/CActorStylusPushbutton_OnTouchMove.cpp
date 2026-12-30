/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx {
    s32 v;
};
struct VB {
    virtual void g0();
    virtual void g1();
    virtual s32 g2(void *a, Fx b, Fx c);
};
struct VA {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(s32 x);
};

/* While dragging, presses or raises the button depending on whether the stylus is in its area. */
extern "C" void CActorStylusPushbutton_OnTouchMove(VA *self) {
    u8 *bytes = (u8 *) self;
    u8 wasPressed;
    s32 inside;
    VB *region;

    if (bytes[0x9c] == 0) {
        return;
    }
    region     = *(VB **) (bytes + 0x74);
    inside     = region->g2(self, *(Fx *) (bytes + 0x80), *(Fx *) (bytes + 0x84));
    wasPressed = bytes[0x9d];
    if (inside == wasPressed) {
        return;
    }
    bytes[0x9d] = (u8) inside;
    self->f9(inside);
}

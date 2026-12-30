/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "m2c.h"
struct VC0 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9(s32);
};

/* When the stylus is released, puts the enabled (+0x9C) button back in the unpressed position. */
extern "C" void CActorStylusPushbutton_OnTouchEnd(void *self) {
    s32 state;
    if (((CActorStylusPushbutton *) self)->enabled == 0) {
        return;
    }
    state                                      = 0;
    ((CActorStylusPushbutton *) self)->pressed = state;
    ((VC0 *) (self))->f9(state);
}

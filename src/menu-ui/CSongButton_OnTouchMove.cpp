/* compiler: 1.2/sp2p3 */
#include "classes.h"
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

/* While dragging, presses or releases the button according to the stylus position, unless the song is already
 * selected (+0x8E). */
extern "C" void CSongButton_OnTouchMove(VA *self) {
    u8 *bytes = (u8 *) self;
    if (bytes[0x8e] != 0) {
        return;
    }
    VB *region   = (VB *) ((CSongButton *) bytes)->hitRegion;
    s32 isInside = region->g2(self, *(Fx *) &((CSongButton *) bytes)->pos.z, *(Fx *) &((CSongButton *) bytes)->rot.x);
    self->f9(isInside);
}

/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
typedef struct {
    s32 v;
} Fx;
struct VB {
    virtual void f0();
    virtual void f1();
    virtual s32 f2(void *a, Fx b, Fx c);
};
extern "C" void CActorSprite_SetFrame(void *a, s32 b);

/* While touched, shows the pressed or normal frame of the button depending on whether the stylus is in its zone. */
extern "C" void CNavButton_OnTouchMove(u8 *self) {
    s32 isInside;
    Fx *pb;
    Fx *pc;
    pb       = (Fx *) &((CNavButton *) self)->pos.z;
    pc       = (Fx *) &((CNavButton *) self)->rot.x;
    isInside = ((VB *) ((CNavButton *) self)->hitRegion)->f2(self, *pb, *pc);
    CActorSprite_SetFrame(self, isInside);
}

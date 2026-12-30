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

/* Shows the pressed arrow while the stylus stays on its area, released as soon as it leaves. */
extern "C" void CArrowButton_OnTouchMove(u8 *self) {
    s32 inside;
    Fx *touchX;
    Fx *touchY;
    touchX = (Fx *) &((CArrowButton *) self)->pos.z;
    touchY = (Fx *) &((CArrowButton *) self)->rot.x;
    inside = ((VB *) ((CArrowButton *) self)->touchRegion)->f2(self, *touchX, *touchY);
    CActorSprite_SetFrame(self, inside);
}

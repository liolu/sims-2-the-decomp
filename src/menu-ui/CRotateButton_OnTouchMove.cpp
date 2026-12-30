/* compiler: 1.2/sp2p3 */
#include "classes.h"
#include "game.h"
#include "m2c.h"
typedef struct {
    s32 v;
} W;
struct VB {
    virtual void f0();
    virtual void f1();
    virtual s32 f2(void *a, W b, W c);
};

extern "C" {
u8 data_0212787c[];
s32 CActorSprite_SetResource(void *, void *);

/* Changes the look of the rotate button depending on whether the stylus is over it, if the button is enabled
 * (+0x94). */
void CRotateButton_OnTouchMove(u8 *self) {
    s32 isInside;
    if (self[0x94] == 0) {
        return;
    }
    isInside = ((VB *) ((CRotateButton *) self)->hitRegion)
                   ->f2(self, *(W *) &((CRotateButton *) self)->pos.z, *(W *) &((CRotateButton *) self)->rot.x);
    ((CRotateButton *) self)->velocity.y =
        (((CRotateButton *) self)->velocity.y & ~0xF000) | (((isInside + 0xD) & 0xF) << 0xC);
    CActorSprite_SetResource(self, data_0212787c + ((isInside + 3) * 8));
}
}

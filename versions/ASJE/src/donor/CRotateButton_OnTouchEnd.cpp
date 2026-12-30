/* compiler: 1.2/sp2p3  */
#include "classes.h"
#include "game.h"
/* func_020c0df0 from sims-2-the/src/auto/func_020c0df0.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef struct {
    s32 v;
} W;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual s32 f2(void *a, W b, W c);
};
extern "C" {
extern void CActorSprite_SetResource(void *, void *);
extern void CObjectButton_Rotate(s32);
extern void Sound_Play(s32);
extern u8 data_02127758;

/* If the stylus is still on the button, plays sound 0x173 and rotates the selected furniture (+0x11C of the menu)
 * by a quarter turn. */
void CRotateButton_OnTouchEnd(u8 *self) {
    VA *region;
    u8 *r4;

    if (self[0x94] == 0) {
        return;
    }
    ((CRotateButton *) self)->velocity.y = (((CRotateButton *) self)->velocity.y & ~0xF000) | 0xD000;
    CActorSprite_SetResource(self, &data_02127758);
    region = (VA *) ((CRotateButton *) self)->hitRegion;
    if (region->f2(self, *(W *) &((CRotateButton *) self)->pos.z, *(W *) &((CRotateButton *) self)->rot.x) == 0) {
        return;
    }
    r4 = (u8 *) ((CRotateButton *) self)->scale.x;
    Sound_Play(0x173);
    CObjectButton_Rotate(*(s32 *) (r4 + 0x11C));
}
}

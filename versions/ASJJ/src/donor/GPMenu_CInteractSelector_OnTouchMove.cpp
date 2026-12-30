/* compiler: 1.2/sp2p3  */
#include "classes.h"
/* func_0206be9c from sims-2-the/src/auto/func_0206be9c.cpp (same code in another game of this workspace), reused by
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
extern void Sound_Play(s32);
extern u8 data_0211f40c[];
extern u8 data_0211f414[];

/* While dragging, presses or releases the action button depending on whether the stylus is in its area. */
void GPMenu_CInteractSelector_OnTouchMove(u8 *self) {
    if (self[0x94] != 0) {
        return;
    }
    if (*(s32 *) (*(u8 **) ((u8 *) ((GPMenu_CInteractSelector *) self)->scale.x + 0xC) + 0x6C) == 2) {
        return;
    }
    if (((VA *) ((GPMenu_CInteractSelector *) self)->touchRegion)
            ->f2(self, *(W *) &((GPMenu_CInteractSelector *) self)->pos.z,
                 *(W *) &((GPMenu_CInteractSelector *) self)->rot.x) != 0) {
        if (self[0x95] != 0) {
            return;
        }
        self[0x95]                                      = 1;
        ((GPMenu_CInteractSelector *) self)->velocity.y = (((GPMenu_CInteractSelector *) self)->velocity.y & ~0xF000) | 0x2000;
        CActorSprite_SetResource(self, data_0211f414);
        if ((((GPMenu_CInteractSelector *) self)->flags & 1) != 1) {
            return;
        }
        Sound_Play(0x161);
        return;
    }
    if (self[0x95] == 0) {
        return;
    }
    self[0x95]                                      = 0;
    ((GPMenu_CInteractSelector *) self)->velocity.y = (((GPMenu_CInteractSelector *) self)->velocity.y & ~0xF000) | 0x1000;
    CActorSprite_SetResource(self, data_0211f40c);
}
}

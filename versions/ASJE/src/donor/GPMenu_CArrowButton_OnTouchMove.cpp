/* compiler: 1.2/sp2p3  */
#include "classes.h"
/* func_0206e4f4 from sims-2-the/src/auto/func_0206e4f4.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef struct {
    s32 v;
} W;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual s32 f2(u8 *, W, W);
};
extern "C" {
extern void CActorSprite_SetFrame(u8 *arg0, s32 arg1);
extern void GPMenu_CTabGoals_MoveSelection(u32 arg0, u32 arg1);

/* Held arrow of the Goals tab: repeats the selection move about every 4 frames while the stylus is on it. */
void GPMenu_CArrowButton_OnTouchMove(u8 *self) {
    VA *region = (VA *) ((GPMenu_CArrowButton *) self)->touchRegion;
    s32 repeatTimer;

    if (region->f2(self, *(W *) &((GPMenu_CArrowButton *) self)->pos.z, *(W *) &((GPMenu_CArrowButton *) self)->rot.x) != 0) {
        CActorSprite_SetFrame(self, 1);
        repeatTimer                             = ((GPMenu_CArrowButton *) self)->scale.y;
        ((GPMenu_CArrowButton *) self)->scale.y = repeatTimer - 1;
        if (repeatTimer != 0) {
            return;
        }
        GPMenu_CTabGoals_MoveSelection((u32) ((GPMenu_CArrowButton *) self)->scale.x, ((GPMenu_CArrowButton *) self)->id);
        ((GPMenu_CArrowButton *) self)->scale.y = 4;
        return;
    }
    CActorSprite_SetFrame(self, 0);
    ((GPMenu_CArrowButton *) self)->scale.y = 0;
}
}

/* compiler: 1.2/sp2p3  */
#include "classes.h"
/* func_0206fb08 from sims-2-the/src/auto/func_0206fb08.cpp (same code in another game of this workspace), reused by
 * tools/donor_match.py */
typedef s32 M2C_UNK;
typedef struct {
    s32 v;
} W;
struct VA {
    virtual void f0();
    virtual void f1();
    virtual s32 f2(void *a, W b, W c);
};
extern "C" {
extern M2C_UNK GPMenu_CTabGoals_SelectAtY(s32, s32);

/* Selects the goal under the stylus when it is in the list area. */
void GPMenu_CListButton_OnTouchMove(void *self) {
    u8 *button = (u8 *) self;
    if (((VA *) ((GPMenu_CListButton *) button)->touchRegion)
            ->f2(self, *(W *) &((GPMenu_CListButton *) button)->pos.z, *(W *) &((GPMenu_CListButton *) button)->rot.x) == 0) {
        return;
    }
    GPMenu_CTabGoals_SelectAtY(((GPMenu_CListButton *) button)->scale.x,
                               (((GPMenu_CListButton *) button)->rot.x >> 12) - 0x35);
}
}

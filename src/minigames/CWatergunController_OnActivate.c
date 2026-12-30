/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02037E78Obj {
    u8 unk_00[4];
    void *unk_04;
} Func02037E78Obj;

void Actor_PlayAnim(void *, s32, s32, s32, s32);

/* On activation, puts the player in the water gun idle pose (looping animation 0x44). */
void CWatergunController_OnActivate(void *self) {
    Func02037E78Obj *ctrl = self;

    Actor_PlayAnim(ctrl->unk_04, 0x44, 1, 1, 0);
}

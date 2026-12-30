#include "m2c.h"

typedef struct Func0201CCDCObj {
    u8 unk_00[0x14];
    s8 unk_14;
} Func0201CCDCObj;

/* Resets the step (+0x14) to 0 so the animation restarts when the controller regains control. */
void CAnimationController_OnActivate(void *self) {
    Func0201CCDCObj *obj = self;

    obj->unk_14 = 0;
}

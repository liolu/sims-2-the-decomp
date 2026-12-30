/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02019724Obj {
    u8 unk_00[0x4];
    s32 unk_04;
    u8 unk_08[0x20];
    s32 unk_28;
} Func02019724Obj;

M2C_UNK Actor_FaceActor(s32, s32, M2C_UNK);

/* Every frame turns the actor toward target +0x28. Never ends by itself and does nothing without a target. */
void CLookAtController_Update(void *self) {
    Func02019724Obj *obj = self;
    s32 target;

    target = obj->unk_28;
    if (target == 0) {
        return;
    }
    Actor_FaceActor(obj->unk_04, target, 0);
}

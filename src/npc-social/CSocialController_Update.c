/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02027218Obj {
    u8 unk_00[0x28];
    s32 unk_28;
} Func02027218Obj;

M2C_UNK SocialGame_Update();

/* Advances the social meeting +0x28 with SocialGame_Update; does nothing for the passive participant (null
 * object). */
void CSocialController_Update(void *self) {
    Func02027218Obj *controller = self;

    if (controller->unk_28 == 0) {
        return;
    }
    SocialGame_Update();
}

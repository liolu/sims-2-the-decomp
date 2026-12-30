/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct Func02067A04Obj {
    u8 unk_00[0x34];
    s32 unk_34;
    u8 unk_38[0x2C];
    s32 unk_64;
} Func02067A04Obj;

void GPMenu_CTabInteract_RefreshTarget(s32, s32);

/* If the Interact tab is open, redraws the name, image and actions of actor actor when it is the current target. */
void GPMenu_CCore_RefreshTarget(void *self, s32 actor) {
    Func02067A04Obj *obj = self;

    if (obj->unk_64 != 0) {
        return;
    }
    GPMenu_CTabInteract_RefreshTarget(obj->unk_34, actor);
}

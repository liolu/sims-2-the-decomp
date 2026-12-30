/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02039944Obj {
    u8 unk_00[4];
    void *unk_04;
} Func02039944Obj;

void Actor_PlayAnim(void *, s32, s32, s32, s32);

/* On activation, plays animation 0x48 where the player takes out the metal detector. */
void CMetalDetectorController_OnActivate(void *self) {
    Func02039944Obj *obj = self;

    Actor_PlayAnim(obj->unk_04, 0x48, 0, 1, 0);
}

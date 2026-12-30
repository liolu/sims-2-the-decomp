/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02089260Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func02089260Obj;

void *CActorSprite_PlayAnimScript(void *, s16, s32);

/* End of press on an action button: plays the sprite animation 0x166B (button released). */
void CActionButton_OnTouchEnd(void *self) {
    Func02089260Obj *obj = (Func02089260Obj *) self;

    CActorSprite_PlayAnimScript(obj, 0x166B, 0);
    obj->unk_04 |= 0x10;
}

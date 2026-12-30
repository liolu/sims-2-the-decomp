/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02089234Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func02089234Obj;

void *CActorSprite_PlayAnimScript(void *, s16, s32);

/* Start of press on an action button: plays the sprite animation 0x1669 (button pushed down). */
void CActionButton_OnTouchStart(void *self) {
    Func02089234Obj *obj = (Func02089234Obj *) self;

    CActorSprite_PlayAnimScript(obj, 0x1669, 0);
    obj->unk_04 |= 0x10;
}

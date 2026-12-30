#include "m2c.h"

typedef struct Func020B9338Obj {
    u8 unk_00[0xAC];
    u16 unk_AC;
} Func020B9338Obj;

/* Clears bit 4 (playing) of the +0xAC flags: the pose stays frozen on the current frame. */
void ModelAnim_Freeze(void *anim) {
    Func020B9338Obj *obj = anim;

    obj->unk_AC &= ~4;
}

#include "m2c.h"

typedef struct Func02018644Src {
    u8 unk_000[0x1FE];
    u16 unk_1FE;
} Func02018644Src;

typedef struct Func02018644Obj {
    u8 unk_0[4];
    Func02018644Src *unk_4;
    u16 *unk_8;
} Func02018644Obj;

/* Stores the actor's current animation (+0x1FE) in the first field of the controller parameters. */
void CController_SaveCurrentAnim(void *self) {
    Func02018644Obj *obj = self;
    *obj->unk_8          = obj->unk_4->unk_1FE;
}

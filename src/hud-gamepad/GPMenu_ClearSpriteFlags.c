#include "m2c.h"

typedef struct Func020682B0Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func020682B0Obj;

/* Clears the bits mask in the flags +4 of sprite self (1 = visible, 0x10 = animation). */
void GPMenu_ClearSpriteFlags(void *self, s32 mask) {
    Func020682B0Obj *obj = self;

    obj->unk_04 &= ~mask;
}

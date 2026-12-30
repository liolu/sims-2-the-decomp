#include "m2c.h"

typedef struct Func020682C4Obj {
    u8 unk_00[4];
    s32 unk_04;
} Func020682C4Obj;

/* Sets the bits spriteFlags in the flags +4 of sprite self (1 = visible, 0x10 = animation). */
void GPMenu_SetSpriteFlags(void *self, s32 spriteFlags) {
    Func020682C4Obj *obj = self;

    obj->unk_04 |= spriteFlags;
}

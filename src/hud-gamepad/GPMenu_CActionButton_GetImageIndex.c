#include "m2c.h"

typedef struct Func0206E2C8Obj {
    u8 unk_00[0xA];
    u16 unk_0A;
} Func0206E2C8Obj;

/* Returns the index of the button's idle image in the gActionButtonImages table: button number (+0xA) x 2 + 2. */
s32 GPMenu_CActionButton_GetImageIndex(void *self) {
    return (((Func0206E2C8Obj *) self)->unk_0A * 2) + 2;
}

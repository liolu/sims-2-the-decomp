#include "m2c.h"

typedef struct Func0206E2FCObj {
    u8 unk_00[0xA];
    u16 unk_0A;
} Func0206E2FCObj;

/* Returns the button number (u16 at +0xA), given when the touch sprite is created. */
u16 GPMenu_GetButtonIndex(void *self) {
    Func0206E2FCObj *obj = self;

    return obj->unk_0A;
}

#include "m2c.h"

typedef struct Func02021230Obj {
    u8 unk_00[0x29];
    s8 unk_29;
} Func02021230Obj;

/* Resets field +0x29 to -1 when the controller takes over; the exact role of this field is unknown. */
void CGoonController_OnActivate(void *self) {
    Func02021230Obj *obj = self;

    obj->unk_29 = -1;
}

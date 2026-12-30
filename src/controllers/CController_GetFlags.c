#include "m2c.h"

typedef struct Func0201879CObj {
    u8 unk_00[0x12];
    u8 unk_12;
} Func0201879CObj;

/* Returns the controller flags (+0x12); bit 0 means to be killed. */
u8 CController_GetFlags(void *self) {
    Func0201879CObj *obj = self;

    return obj->unk_12;
}

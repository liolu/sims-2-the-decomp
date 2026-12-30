#include "m2c.h"

typedef struct Func020187ACObj {
    u8 unk_00[0x12];
    u8 unk_12;
} Func020187ACObj;

/* Adds flags to the controller (+0x12); bit 0 requests its destruction at the next purge. */
void CController_AddFlags(void *self, s32 newFlags) {
    Func020187ACObj *obj = self;

    obj->unk_12 |= newFlags;
}

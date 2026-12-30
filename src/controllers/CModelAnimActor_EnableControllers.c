#include "m2c.h"

typedef struct Func020117D0Obj {
    u8 unk_00[0x20C];
    s8 unk_20C;
} Func020117D0Obj;

/* Enables or disables the execution of the actor's controllers (+0x20C). */
void CModelAnimActor_EnableControllers(void *self, s8 enabled) {
    Func020117D0Obj *obj = self;
    obj->unk_20C         = enabled;
}

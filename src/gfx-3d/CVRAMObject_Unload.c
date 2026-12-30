#include "m2c.h"

typedef struct Func020BC054Obj {
    u8 unk_00[0x10];
    s8 unk_10;
} Func020BC054Obj;

/* Base version of the unload: only marks the object as not loaded (+0x10) and returns 1. */
s32 CVRAMObject_Unload(void *self) {
    ((Func020BC054Obj *) self)->unk_10 = 0;
    return 1;
}

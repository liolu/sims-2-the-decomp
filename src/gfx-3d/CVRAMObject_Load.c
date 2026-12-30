#include "m2c.h"

typedef struct Func020BC044Obj {
    u8 unk_00[0x10];
    s8 unk_10;
} Func020BC044Obj;

/* Base version of the VRAM load: only marks the object as loaded (+0x10) and returns 1. */
s32 CVRAMObject_Load(void *self) {
    ((Func020BC044Obj *) self)->unk_10 = 1;
    return 1;
}

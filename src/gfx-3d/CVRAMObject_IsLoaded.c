#include "m2c.h"

typedef struct Func020BC46CObj {
    u8 unk_00[0x10];
    u8 unk_10;
} Func020BC46CObj;

/* Returns 1 if the object is loaded in VRAM (byte +0x10 non-zero), otherwise 0. */
s32 CVRAMObject_IsLoaded(void *self) {
    Func020BC46CObj *vramObject = self;

    if (vramObject->unk_10 != 0) {
        return 1;
    }
    return 0;
}

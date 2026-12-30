#include "m2c.h"

typedef struct Func02053340Obj {
    u8 unk_00[0x34];
    s8 unk_34;
} Func02053340Obj;

/* Signals at the end of a frame that the VBlank processes may run (byte +0x34 of the list). */
void IVBlankProcess_SetFrameReady(void *self) {
    ((Func02053340Obj *) self)->unk_34 = 1;
}

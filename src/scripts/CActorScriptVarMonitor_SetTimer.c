#include "m2c.h"

typedef struct Func020158F4Obj {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s8 unk_18;
    /* 0x19 */ u8 unk_19[0x3];
    /* 0x1C */ s16 unk_1C;
} Func020158F4Obj;

/* Switches the monitor to mode 2: it triggers after timer frames, stored at +0x1C. */
void CActorScriptVarMonitor_SetTimer(void *self, s16 timer) {
    Func020158F4Obj *obj = self;

    obj->unk_18 = 2;
    obj->unk_1C = timer;
}

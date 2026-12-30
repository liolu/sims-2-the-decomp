#include "m2c.h"

typedef struct Func02015904Obj {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s8 unk_18;
    /* 0x19 */ u8 unk_19[0x3];
    /* 0x1C */ s16 unk_1C;
} Func02015904Obj;

/* Switches the monitor to mode 1: it triggers when State flag number flagId (stored at +0x1C) becomes true. */
void CActorScriptVarMonitor_WaitForFlag(void *self, s16 flagId) {
    Func02015904Obj *obj = self;

    obj->unk_18 = 1;
    obj->unk_1C = flagId;
}

/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02029A68Src {
    u8 unk_00[0x10];
    u8 unk_10;
} Func02029A68Src;

typedef struct Func02029A68Obj {
    u8 unk_00[0x18];
    Func02029A68Src unk_18;
} Func02029A68Obj;

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Sets up the arcade machine controller (type 0x31): copies the machine game number (+0x10), an index into
 * gArcadeModes (12 bytes per game). */
void CArcadeController_SetParams(s32 controller, s32 params) {
    Func02029A68Obj *obj = (Func02029A68Obj *) controller;
    Func02029A68Src *src = (Func02029A68Src *) params;

    ControllerParams_Copy((s32) &obj->unk_18, (s32) src);
    obj->unk_18.unk_10 = src->unk_10;
}

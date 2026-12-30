/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func02027244Obj {
    u8 unk_00[0x18];
    u8 unk_18[0xC]; /* sub-object, copied from the params by ControllerParams_Copy */
    u8 unk_24[4];
    s32 unk_28;
    s32 unk_2C;
} Func02027244Obj;

typedef struct Func02027244Params {
    u8 unk_00[0x10];
    s32 unk_10;
    s32 unk_14;
} Func02027244Params;

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Configures the social meeting controller (type 0xD): copies the meeting object (+0x10, 0 for the passive NPC)
 * and value +0x14, of unknown role. */
void CSocialController_SetParams(s32 self, s32 source) {
    Func02027244Obj *obj       = (Func02027244Obj *) self;
    Func02027244Params *params = (Func02027244Params *) source;

    ControllerParams_Copy((s32) obj->unk_18, source);
    obj->unk_28 = params->unk_10;
    obj->unk_2C = params->unk_14;
}

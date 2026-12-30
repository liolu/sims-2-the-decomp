/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func0202a6e4Obj {
    u8 unk_00[0x18];
    u8 unk_18[0xC]; /* sub-object, copied from the params by ControllerParams_Copy */
    u8 unk_24[4];
    s32 unk_28;
} Func0202a6e4Obj;

typedef struct Func0202a6e4Params {
    u8 unk_00[0x10];
    s32 unk_10;
} Func0202a6e4Params;

void ControllerParams_Copy(M2C_UNK, M2C_UNK);

/* Sets up a paintable picture controller (type 0xF): copies the picture number (+0x10), an index into gPaintings
 * (0x302 bytes per picture). */
void CArtGalleryPaintingController_SetParams(s32 controller, s32 paramBlock) {
    Func0202a6e4Obj *obj       = (Func0202a6e4Obj *) controller;
    Func0202a6e4Params *params = (Func0202a6e4Params *) paramBlock;

    ControllerParams_Copy((s32) obj->unk_18, paramBlock);
    obj->unk_28 = params->unk_10;
}

/* compiler: 1.2/sp2p3  */
#include "engine.h"
#include "m2c.h"

typedef struct Func01FFD3F8Obj {
    u8 unk_00[0x8];
    s32 unk_08;
    u8 unk_0C[0x14];
    void (*unk_20)(struct Func01FFD3F8Obj *);
    u8 unk_24[0x6D];
    u8 unk_91;
} Func01FFD3F8Obj;

typedef struct Func01FFD3F8Data {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
} Func01FFD3F8Data;

void NNS_G3dGeSendDL(M2C_UNK, M2C_UNK);

/* Default shape handler: sends the shape's display list, with user callbacks around it. */
void NNSi_G3dFuncSbc_SHP_InternalDefault(s32 renderState, s32 option, s32 shape) {
    Func01FFD3F8Obj *obj        = (Func01FFD3F8Obj *) renderState;
    Func01FFD3F8Data *shapeData = (Func01FFD3F8Data *) shape;
    s32 skip;
    u8 timing;

    if (obj->unk_20 != NULL) {
        timing = obj->unk_91;
    } else {
        timing = 0;
    }
    if (timing == 1) {
        obj->unk_08 = obj->unk_08 & ~0x40;
        obj->unk_20(obj);
        if (obj->unk_20 != NULL) {
            timing = obj->unk_91;
        } else {
            timing = 0;
        }
        skip = obj->unk_08 & 0x40;
    } else {
        skip = 0;
    }
    if ((skip == 0) && !(obj->unk_08 & 0x100)) {
        NNS_G3dGeSendDL(shape + shapeData->unk_08, shapeData->unk_0C);
    }
    if (timing == 2) {
        obj->unk_08 = obj->unk_08 & ~0x40;
        obj->unk_20(obj);
        if (obj->unk_20 != NULL) {
            timing = obj->unk_91;
        } else {
            timing = 0;
        }
    }
    if (timing != 3) {
        return;
    }
    obj->unk_08 = obj->unk_08 & ~0x40;
    obj->unk_20(obj);
}

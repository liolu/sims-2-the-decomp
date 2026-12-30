/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020BD778Obj {
    s8 unk_00;
    s8 unk_01;
    u8 unk_02[0x56];
    u8 unk_58[1];
} Func020BD778Obj;

M2C_UNK ModelRes_Ctor(void *);

/* Builds an empty 3D model: not loaded, full drawing, resource at +0x58 initialised. */
Func020BD778Obj *Model_Ctor(Func020BD778Obj *model) {
    model->unk_00 = 0;
    model->unk_01 = 0;
    ModelRes_Ctor(model->unk_58);
    return model;
}

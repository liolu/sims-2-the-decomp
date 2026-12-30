/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020272e4Obj {
    u8 unk_00[0x10];
    s32 unk_10;
    s32 unk_14;
} Func020272e4Obj;

void ControllerParams_Ctor(void *);
void ControllerParams_SetType(void *, s32);

/* Constructor of the CSocialController parameters: null meeting object (+0x10) and null value +0x14. */
void *CSocialControllerParams_Ctor(void *memory) {
    Func020272e4Obj *params = memory;

    ControllerParams_Ctor(params);
    ControllerParams_SetType(params, 0xD);
    params->unk_10 = 0;
    params->unk_14 = 0;
    return params;
}

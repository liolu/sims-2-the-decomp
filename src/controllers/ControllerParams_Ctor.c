#include "m2c.h"

typedef struct Func02018ad0Obj {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 unk_0C;
} Func02018ad0Obj;

/* Constructor of the controller parameters: data (+4), end callback (+8) and type (+0xC) set to zero. */
void ControllerParams_Ctor(Func02018ad0Obj *params) {
    params->unk_0C = 0;
    params->unk_02 = 1;
    params->unk_00 = 0;
    params->unk_08 = 0;
    params->unk_04 = 0;
}

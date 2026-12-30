#include "m2c.h"

typedef struct Func02077A94Obj {
    s8 unk_00;
    u8 unk_01[0x22];
    s8 unk_23;
    u8 unk_24[4];
    s32 unk_28;
} Func02077A94Obj;

/* Constructor of the mission state: mission 0, counter +0x23 zero and date of the last goal (+0x28) set to the
 * empty value 0x80000000. */
void Goal_Ctor(void *goals) {
    Func02077A94Obj *self = goals;

    self->unk_28 = 0x80000000;
    self->unk_00 = 0;
    self->unk_23 = 0;
}

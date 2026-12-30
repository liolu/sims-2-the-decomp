/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Set();

typedef struct Func02077a64Obj {
    s8 unk_00;
    u8 unk_01[0x22];
    s8 unk_23;
    s8 unk_24;
} Func02077a64Obj;

/* Resets the missions for a new game: mission 0, 0x22 goals cleared and counters +0x23 and +0x24 zero. */
void Goal_Reset(void *goals) {
    Func02077a64Obj *self = (Func02077a64Obj *) goals;

    Mem_Set(self->unk_01, 0, 0x22);
    self->unk_23 = 0;
    self->unk_24 = 0;
    self->unk_00 = 0;
}

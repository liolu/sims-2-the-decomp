#include "globals.h"
#include "m2c.h"

typedef struct Func020dae58Obj {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s8 unk_14;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
} Func020dae58Obj;

/* Initializes an actor's ground mover: body and box 0, ground snap over 3 units (+8), slope limit 0xB33 (+0xC),
 * step of one unit (+0x10), not on the ground. */
void GroundMover_Ctor(Func020dae58Obj *mover) {
    mover->unk_00 = 0;
    mover->unk_04 = 0;
    mover->unk_08 = data_02142eb8;
    mover->unk_0C = data_02142eb4;
    mover->unk_10 = data_02142ebc;
    mover->unk_14 = 0;
    mover->unk_18 = 0;
    mover->unk_1C = 0;
    mover->unk_20 = 0;
}

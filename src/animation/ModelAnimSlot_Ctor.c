#include "m2c.h"

typedef struct Func020b8f58Obj {
    s32 unk_00;
    u16 unk_04;
} Func020b8f58Obj;

/* Initializes an empty animation slot: no object, file number 0xFFFF. */
void ModelAnimSlot_Ctor(Func020b8f58Obj *slot) {
    slot->unk_00 = 0;
    slot->unk_04 = 0xFFFF;
}

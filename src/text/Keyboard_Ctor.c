/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02089DC0Obj {
    u8 unk_00[0x76];
    u8 unk_76[0x36];
    u8 unk_AC[0x10];
    s8 unk_BC;
    u8 unk_BD[2];
    s8 unk_BF;
    u8 unk_C0[4];
    s8 unk_C4;
} Func02089DC0Obj;

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);

/* Touch keyboard constructor: empty text, no key pressed (+0xBF = -1), not opened yet (+0xC4 = 0). */
void *Keyboard_Ctor(void *self) {
    Func02089DC0Obj *obj = self;

    obj->unk_BC = 0;
    obj->unk_BF = -1;
    obj->unk_C4 = 0;
    Mem_Set(obj->unk_76, 0, sizeof(obj->unk_76));
    return obj;
}

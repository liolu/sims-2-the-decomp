/* compiler: 1.2/sp2p3  */
#include "m2c.h"

M2C_UNK Mem_Set(void *, M2C_UNK, M2C_UNK);

typedef struct Func0205EDE8Obj {
    u8 unk_00[6];
    s8 unk_06;
    s8 unk_07;
    s8 unk_08;
    s8 unk_09;
} Func0205EDE8Obj;

/* Zeroes the wardrobe (game state +0xC): 6 choices, worn type 0, previous type 6 (none). */
void *Clothing_Ctor(void *arg0) {
    Func0205EDE8Obj *obj = arg0;

    Mem_Set(arg0, 0, 6);
    obj->unk_06 = 0;
    obj->unk_07 = 6;
    obj->unk_08 = 0;
    obj->unk_09 = 0;
    return arg0;
}

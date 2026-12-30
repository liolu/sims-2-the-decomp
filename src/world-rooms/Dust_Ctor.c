#include "m2c.h"

typedef struct Func0205F3E8Obj {
    u8 unk_00[0x2C];
    s32 unk_2C[33];
    s32 unk_B0;
} Func0205F3E8Obj;

/* Constructor of the hotel dirt: sets the 33 room times and the global time to the empty value 0x80000000. */
void Dust_Ctor(void *dust) {
    Func0205F3E8Obj *obj = dust;
    s32 *roomTime;

    roomTime = obj->unk_2C;
    do {
        *roomTime = 0x80000000;
        roomTime++;
    } while (roomTime != &obj->unk_B0);
    obj->unk_B0 = 0x80000000;
}

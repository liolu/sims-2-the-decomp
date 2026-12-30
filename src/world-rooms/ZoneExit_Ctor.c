/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0209B9E4Obj {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s8 unk_18;
    /* 0x19 */ u8 unk_19[3];
    /* 0x1C */ s32 unk_1C;
} Func0209B9E4Obj;

M2C_UNK Zone_BaseCtor();

/* Constructor of a type 0x12 zone, an exit to another room, with no door attached (+0x1C = 0). */
void *ZoneExit_Ctor(void *arg0) {
    Func0209B9E4Obj *obj = arg0;

    Zone_BaseCtor();
    obj->unk_1C = 0;
    obj->unk_18 = 0x12;
    return obj;
}

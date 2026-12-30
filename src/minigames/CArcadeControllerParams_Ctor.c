/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02029CF4Obj {
    u8 unk_00[0x10];
    s8 unk_10;
} Func02029CF4Obj;

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor(void *);

/* Constructor of the CArcadeController parameters: type 0x31 and game number 0xA (+0x10), to be replaced by the
 * caller. */
void *CArcadeControllerParams_Ctor(void *block) {
    Func02029CF4Obj *obj = block;

    ControllerParams_Ctor(obj);
    ControllerParams_SetType(obj, 0x31);
    obj->unk_10 = 0xA;
    return obj;
}

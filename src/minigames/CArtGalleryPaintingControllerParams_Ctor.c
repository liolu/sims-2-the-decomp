/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0202A99CObj {
    u8 unk_00[0x10];
    s32 unk_10;
} Func0202A99CObj;

M2C_UNK ControllerParams_SetType(void *, M2C_UNK);
M2C_UNK ControllerParams_Ctor(void *);

/* Constructor of the CArtGalleryPaintingController parameters: type 0xF and picture number 0 (+0x10). */
void *CArtGalleryPaintingControllerParams_Ctor(void *arg0) {
    Func0202A99CObj *obj = arg0;

    ControllerParams_Ctor(obj);
    ControllerParams_SetType(obj, 0xF);
    obj->unk_10 = 0;
    return obj;
}

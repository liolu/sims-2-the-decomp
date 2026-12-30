/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020275e8Target {
    u8 unk_00[0x128];
    void *unk_128;
} Func020275e8Target;

typedef struct Func020275e8Obj {
    u8 unk_00[0x13];
    s8 unk_13;
    u8 unk_14[0x14];
    Func020275e8Target *unk_28;
    u16 unk_2C;
    s32 unk_30;
} Func020275e8Obj;

M2C_UNK CControllerManager_SendMessage(void **, u16, s32, M2C_UNK);

/* Sends message +0x2C with argument +0x30 to actor +0x28, then ends immediately. */
void CMessageController_Update(void *self) {
    Func020275e8Obj *obj = self;

    CControllerManager_SendMessage(&obj->unk_28->unk_128, obj->unk_2C, obj->unk_30, 2);
    obj->unk_13 = 1;
}

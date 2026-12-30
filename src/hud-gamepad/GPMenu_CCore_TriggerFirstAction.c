/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func020679C0Obj {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 unk_34;
    /* 0x38 */ u8 unk_38[0x2C];
    /* 0x64 */ s32 unk_64;
    /* 0x68 */ u8 unk_68[0x4];
    /* 0x6C */ s32 unk_6C;
} Func020679C0Obj;

M2C_UNK GPMenu_CTabInteract_TriggerFirstAction(s32);

/* If the Interact tab is open and locked on a target (+0x6C = 1), runs the first action of this target again. */
void GPMenu_CCore_TriggerFirstAction(void *self) {
    Func020679C0Obj *obj = self;

    if (obj->unk_64 != 0) {
        return;
    }
    if (obj->unk_6C != 1) {
        return;
    }
    GPMenu_CTabInteract_TriggerFirstAction(obj->unk_34);
}

/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0202C54CObj {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x20];
    /* 0x28 */ s32 unk_28;
} Func0202C54CObj;

M2C_UNK Sound_SetPosition(s32, s32);

/* Makes the looping sound (+0x28), if any, follow the decorative object position; nothing if the handle is -1. */
void CDecorativeController_Update(void *self) {
    Func0202C54CObj *controller = self;
    s32 handle;

    handle = controller->unk_28;
    if (handle == -1) {
        return;
    }
    Sound_SetPosition(handle, controller->unk_04 + 0x78);
}

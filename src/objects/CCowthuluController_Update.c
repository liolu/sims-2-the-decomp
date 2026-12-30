/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0202B964Obj {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x20];
    /* 0x28 */ s32 unk_28;
} Func0202B964Obj;

M2C_UNK Sound_SetPosition(s32, s32);

/* Moves the looping sound (+0x28) with the actor; does nothing if no sound is playing (-1). */
void CCowthuluController_Update(void *self) {
    Func0202B964Obj *controller = self;
    s32 handle;

    handle = controller->unk_28;
    if (handle == -1) {
        return;
    }
    Sound_SetPosition(handle, controller->unk_04 + 0x78);
}

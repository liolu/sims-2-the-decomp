/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func02067990Obj {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ u8 unk_3C[0x28];
    /* 0x64 */ s32 unk_64;
} Func02067990Obj;

M2C_UNK GPMenu_CTabPockets_Refresh(s32);

/* If the Pockets tab is open (+0x64 = 1), reloads its items and cancels the selection, for example after eating. */
void GPMenu_CCore_RefreshPockets(void *self) {
    Func02067990Obj *obj = self;

    if (obj->unk_64 != 1) {
        return;
    }
    GPMenu_CTabPockets_Refresh(obj->unk_38);
}

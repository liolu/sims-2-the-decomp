#include "m2c.h"

typedef struct Func020158E0Obj {
    u8 unk_00[0x10];
    s32 unk_10;
    s32 unk_14;
    s8 unk_18;
} Func020158E0Obj;

/* Switches the monitor to mode 3: it will open the conversation (menu 0xE) with the two parameters stored at +0x10
 * and +0x14. */
void CActorScriptVarMonitor_SetConversation(void *self, s32 firstParam, s32 secondParam) {
    Func020158E0Obj *obj = self;

    obj->unk_10 = firstParam;
    obj->unk_14 = secondParam;
    obj->unk_18 = 3;
}

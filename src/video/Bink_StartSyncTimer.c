#include "m2c.h"

s32 RADTimerRead();

typedef struct Func020de414Obj {
    u8 unk_000[0x258];
    s32 unk_258;
    u8 unk_25C[0xC];
    s32 unk_268;
    s32 unk_26C;
    u8 unk_270[0xC0];
    s32 unk_330;
} Func020de414Obj;

/* Starts the video synchronisation clock (+0x268) and the reference frame (+0x26C) if it is not running yet. */
void Bink_StartSyncTimer(void *bink) {
    Func020de414Obj *obj = (Func020de414Obj *) bink;

    if (obj->unk_268 != 0) {
        return;
    }
    obj->unk_268 = RADTimerRead();
    obj->unk_26C = obj->unk_258 - 1;
    obj->unk_330 = 0;
}

#include "m2c.h"

typedef struct Func020A8688Obj {
    u8 unk_000[0xA6C];
    u8 unk_A6C;
} Func020A8688Obj;

/* Microphone recording-finished callback: sets bit 2 of +0xA6C of the mixer received in mixer. */
void CMusicGame_OnMicFinished(s32 arg0, void *mixer) {
    Func020A8688Obj *obj = mixer;

    obj->unk_A6C |= 2;
}

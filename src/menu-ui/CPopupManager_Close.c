#include "m2c.h"

typedef struct Func020586fcObj {
    u8 unk_00[0x8];
    s32 unk_08;
    s32 unk_0C;
    u8 unk_10[0xC];
    s32 unk_1C;
    s32 unk_20;
} Func020586fcObj;

/* Closes the displayed message: state 3 (slide down) over 8 frames, result 0 at +0xC; call it when a save started
 * by the message is done. */
void CPopupManager_Close(void *self) {
    Func020586fcObj *popup = self;

    popup->unk_08 = 3;
    popup->unk_1C = 0;
    popup->unk_20 = 8;
    popup->unk_0C = 0;
}

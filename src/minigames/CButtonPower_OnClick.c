/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv009_0214a6a4Sub {
    u8 unk_00[0x3C];
    u8 unk_3C[0x60];
    s32 unk_9C;
    u8 unk_A0[0x30];
    s32 unk_D0;
} FuncOv009_0214a6a4Sub;

typedef struct FuncOv009_0214a6a4Obj {
    u8 unk_00[0x90];
    FuncOv009_0214a6a4Sub *unk_90;
} FuncOv009_0214a6a4Obj;

void Sound_Play(s32);
void MetalDetector_SetDisplayState(void *, s32);

/* Press on on/off: goes from state 3 (on) to 4 (switching off), otherwise to 2 (switching on), or 0 (closing) if
 * energy is zero; plays sound 0x26F. */
void CButtonPower_OnClick(void *self) {
    FuncOv009_0214a6a4Obj *obj = self;
    FuncOv009_0214a6a4Sub *detector;
    s32 newState;

    detector = obj->unk_90;
    if (detector->unk_9C == 3) {
        newState = 4;
    } else {
        newState = 2;
    }
    detector->unk_9C = newState;
    if (detector->unk_9C == 2) {
        if (detector->unk_D0 == 0) {
            detector->unk_9C = 0;
        }
    }
    MetalDetector_SetDisplayState(detector->unk_3C, detector->unk_9C);
    Sound_Play(0x26F);
}

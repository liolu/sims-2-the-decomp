/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv0050214A944Vtable {
    u8 unk_00[0x24];
    void (*unk_24)(void **self, s32 arg1);
} FuncOv0050214A944Vtable;

/* At the start of a touch, puts the simple button in the pressed state by calling SetPressed with 1. */
void CPushButton_OnTouchStart(void **button) {
    FuncOv0050214A944Vtable *vtable = *button;

    vtable->unk_24(button, 1);
}

/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct FuncOv0050214A968Vtable {
    u8 unk_00[0x24];
    void (*unk_24)(void **self, s32 arg1);
} FuncOv0050214A968Vtable;

/* When the click is confirmed, releases the simple button by calling SetPressed with 0. */
void CPushButton_OnClick(void **button) {
    FuncOv0050214A968Vtable *vtable = *button;

    vtable->unk_24(button, 0);
}

#include "m2c.h"

typedef struct FuncOv0050214AA54Obj {
    u8 unk_00[0x8E];
    s8 unk_8E;
} FuncOv0050214AA54Obj;

/* When the click is confirmed, marks the song as selected (+0x8E = 1); the button then stays pressed. */
void CSongButton_OnClick(void *self) {
    FuncOv0050214AA54Obj *button = self;

    button->unk_8E = 1;
}

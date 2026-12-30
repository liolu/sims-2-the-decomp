/* compiler: 1.2/sp2p3  */
#include "m2c.h"

typedef struct Func0206C324Obj {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08[0x88];
    /* 0x90 */ s32 unk_90;
} Func0206C324Obj;

M2C_UNK GPMenu_CTabPockets_ReleaseItem(s32);

/* End of the drag of a visible pocket item: handles its drop on one of the two action buttons. */
void GPMenu_CPocketButton_OnTouchEnd(void *self) {
    Func0206C324Obj *button = self;

    if ((button->unk_04 & 1) != 1) {
        return;
    }
    GPMenu_CTabPockets_ReleaseItem(button->unk_90);
}
